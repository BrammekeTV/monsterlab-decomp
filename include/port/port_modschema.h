// PC port: the mod tool's decoders (port_modschema.cpp, docs/concepts/mod-tools.md "Decoders"). Every file of a mod
// is shown as named fields: a binary file as records described by a schema (name, offset, type, unit, enum names,
// flag bits, colours, positions), a JSON file as its members, mod.ini as its keys. What is not understood stays
// visible as an "unknown" field with its offset, so every byte of a file belongs to exactly one field.
//
// Editing writes the fields back into the file's own bytes; nothing else is rewritten. So a file that is opened and
// saved with no change is the same file, byte for byte: MsRoundTrip() checks that (decode every field, encode it
// again into a copy, compare), and tools/modtool_roundtrip_test.py runs it over every file of the project's mods.
// Only bytes that the mod made are read and described here: nothing of the game is embedded.
#ifndef PORT_MODSCHEMA_H
#define PORT_MODSCHEMA_H

#include <memory>
#include <string>
#include <vector>

#include "types.h"

// ---------------------------------------------------------------- binary records

enum MsType : u8 { MS_U8, MS_S8, MS_U16, MS_S16, MS_U32, MS_S32, MS_F32, MS_CHARS, MS_BYTES };
enum MsView : u8 {
    MSV_NUM,        // a number (with `scale` and `unit`)
    MSV_HEX,        // a number shown in hex (offsets, addresses, raw words)
    MSV_ENUM,       // one of `names`
    MSV_FLAGS,      // bits: `names` are the masks, shown as check boxes; bits with no name stay as they are
    MSV_BOOL,       // 0 / 1
    MSV_RGB,        // count 3 (or the first 3 of 4): a colour; u8 0-255, f32 1.0 = full (above is brighter)
    MSV_RGBA,       // count 4: a colour with alpha
    MSV_RGB565,     // a u16 colour, 5:6:5
    MSV_POS,        // count 3: a position (the level editor's gizmo can move it)
    MSV_TEXT,       // MS_CHARS: a zero-padded name
    MSV_HASH,       // a u32 name hash (shown with its name when the tool knows it)
    MSV_BITS,       // a word of bit fields (`bits`), each shown and edited by itself
};

struct MsName { long long value; std::string name; };
struct MsBits { std::string name; u8 shift, width; std::vector<MsName> names; };   // names: what its values mean (may be empty)

struct MsField {
    std::string name;
    u32 off = 0;
    MsType type = MS_U32;
    u16 count = 1;                    // elements: 3 for a position, n for chars / bytes
    MsView view = MSV_NUM;
    std::string unit, help;
    std::vector<MsName> names;        // MSV_ENUM: values; MSV_FLAGS: bit masks
    std::vector<MsBits> bits;         // MSV_BITS
    double scale = 1;                 // shown = stored * scale (fixed point: 1/8192 ...)
    bool unknown = false;             // not understood: shown with its offset, editable as bytes
    bool readOnly = false;            // derived from the rest of the file (sizes, offsets): changing it would break it
    u32 ElemSize() const;
    u32 Size() const { return ElemSize() * count; }
    // Chained setters, for schemas written as one expression per field.
    MsField& Unit(const char* u) { unit = u; return *this; }
    MsField& Help(const char* h) { help = h; return *this; }
    MsField& View(MsView v) { view = v; return *this; }
    MsField& Scale(double s) { scale = s; return *this; }
    MsField& RO(void) { readOnly = true; return *this; }
    MsField& Enum(std::initializer_list<MsName> n) { names = n; view = MSV_ENUM; return *this; }
    MsField& Flags(std::initializer_list<MsName> n) { names = n; view = MSV_FLAGS; return *this; }
    MsField& Bits(const std::vector<MsBits>& b) { bits = b; view = MSV_BITS; return *this; }
};

struct MsSchema {
    std::string name;
    u32 size = 0;
    bool little = false;              // little-endian (the port's own headers); else big-endian (the console's data)
    std::vector<MsField> fields;
    MsSchema() {}
    MsSchema(const char* n, u32 s, bool le) : name(n), size(s), little(le) {}
    MsField& Add(const char* n, u32 off, MsType t, u16 count = 1);
    // Sorts the fields and covers every byte no field names with an "unknown +0xNN" field (offset kept).
    // FALSE when two fields overlap or one runs past `size` (a mistake in the schema).
    bool Finish(std::string* why = NULL);
};

// One element of a field, as a number (chars and bytes: their byte). Little or big endian as the schema says.
double MsGet(const MsSchema& s, const MsField& f, const u8* rec, int i = 0);
// Writes it back; a float that is NaN in both keeps its bits. Values are clamped to the field's range.
void   MsSet(const MsSchema& s, const MsField& f, u8* rec, double v, int i = 0);
// The value as a person reads it: "2 (billboard | impact)", "1.500 m", "#FFA040", "\"mh_wood\"".
std::string MsText(const MsSchema& s, const MsField& f, const u8* rec);

// ---------------------------------------------------------------- JSON that keeps every byte

// A JSON document as a tree that keeps the text around every value. A value that was not changed is written as it
// was read (spaces, line breaks, number spelling); a changed one is written fresh, its neighbours stay.
struct MsJson {
    char kind = 0;                    // 'o' object, 'a' array, 's' string, 'n' number, 'b' true/false, 'z' null
    std::string raw;                  // the value's text as read (a string with its quotes and escapes)
    std::string str;                  // a string's value (UTF-8)
    double num = 0;
    bool dirty = false;               // changed: written fresh
    std::vector<std::string> keys;    // an object's keys, in order
    std::vector<MsJson> kids;         // members / elements
    std::vector<std::string> gaps;    // container: the text before each child ("{\n  \"key\": "), and after the last one
    MsJson* Get(const char* key);
    void SetNum(double v);
    void SetStr(const std::string& v);
    void SetBool(bool v);
    MsJson& Append(const MsJson& like);        // array: a copy of `like` behind the last element
    void Remove(size_t i);
    void Touch(void) { dirty = true; }
};
// FALSE and where in `why` ("line 3, column 7: ...").
bool MsJsonParse(const std::string& text, MsJson* out, std::string* why);
std::string MsJsonWrite(const MsJson& j);

// ---------------------------------------------------------------- a decoded file

enum MsItemKind : u8 {
    MSI_GROUP,        // a heading: what follows belongs to it
    MSI_RECORD,       // fields of `schema` at `off`
    MSI_PIXELS,       // a picture: w x h, GX format `fmt`, `levels` mip levels (shown, exported, replaced from a PNG)
    MSI_DLIST,        // GX display list commands (their records are the children)
    MSI_BYTES,        // bytes the tool cannot read (shown in hex with their offset)
    MSI_JSON,         // a JSON value (`json` is its path of keys / indices)
    MSI_INI,          // a line of mod.ini (`line`)
};

#define MS_FMT_PNG 0x100

struct MsItem {
    std::string label;                // what it is, for a person: "texture 2: mh_wood, 256 x 256 CMPR"
    MsItemKind kind = MSI_GROUP;
    int parent = -1;
    std::vector<int> kids;
    int schema = -1;                  // MsDoc::schemas index
    u32 off = 0, size = 0;            // bytes of the file it covers
    u32 count = 0;                    // MSI_RECORD: a table of this many records one after the other (0: one)
    u32 w = 0, h = 0, fmt = 0, levels = 0;   // MSI_PIXELS (fmt: a GX texture format, or MS_FMT_PNG: a PNG's own deflated rows)
    std::vector<int> json;            // MSI_JSON: path from the root (child indices)
    int line = -1;                    // MSI_INI
    std::string note;                 // a hint shown under it ("what the port does with this")
};

struct MsDoc {
    std::string path, name, kind, error;      // kind: "model (.mlm)", "part (.part)", "rooms", ...
    std::vector<u8> bytes;            // the file as it is now (edited)
    std::vector<u8> disk;             // as it was read
    std::vector<std::unique_ptr<MsSchema>> schemas;
    std::vector<MsItem> items;        // [0]: the file
    bool isJson = false, isIni = false, isPng = false;
    MsJson json;                      // a JSON file: its tree (bytes are written from it)
    std::vector<std::string> ini;     // mod.ini: its lines, as read (with their line ends)
    int AddItem(int parent, MsItemKind k, const std::string& label, u32 off = 0, u32 size = 0, int schema = -1);
    int AddSchema(MsSchema* s);       // takes it; Finish() must have been called
    int Record(int parent, const std::string& label, int schema, u32 off);
    const MsSchema* SchemaOf(const MsItem& it) const { return it.schema >= 0 ? schemas[it.schema].get() : NULL; }
    bool Dirty(void) const;
    void Sync(void);                  // JSON / ini: bytes from the tree / lines
};

// Reads and decodes a mod file by its name and first bytes. FALSE when it cannot be read (the doc's error says why);
// a file of a kind the tool does not know is shown as bytes and still counts as decoded.
bool MsOpen(const std::string& path, MsDoc* d);
bool MsDecode(MsDoc* d);              // d->bytes (and path, for the kind) already set
bool MsSave(MsDoc* d, std::string* why);
// Decodes every field and encodes it again into a copy of the bytes; "" when the copy is the same, byte for byte,
// and every byte of the file belongs to one item; else what differs (field and offset).
std::string MsRoundTrip(const MsDoc& d);

// How many items of each kind, fields and unknown bytes: "312 records, 2 pictures, 0 unknown bytes".
std::string MsSummary(const MsDoc& d);

// The tool's page (port_modtool_modfiles.cpp): every file of the active mod, decoded and editable.
void MtModFilesDraw(void);
bool MtModFilesDirty(void);
bool MtModFilesSave(void);
void MtModFilesSelect(const char* what);   // "<file>" or "<file>#<item label prefix>" (headless screenshots)

// --modtool-roundtrip DIR: decodes every file under DIR (a mod folder or a folder of mods), encodes it again and
// compares; prints one line per file and "ROUNDTRIP OK n files" or "ROUNDTRIP FAIL". Needs no game data.
int PortModToolRoundTrip(const char* dir);
int PortSelfTestModSchema(void);

#endif
