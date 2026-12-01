// PC platform layer: the first-run screen that asks for the player's own Monster Lab disc. It runs
// before the game starts, when no game data was found: a small window of its own, drawn with Dear
// ImGui, with Windows' file and folder dialogs. The player picks a disc image (.iso, .wbfs, .rvz) or a folder
// with the extracted disc; the header is checked (port_disc.cpp) and the verdict is shown in words.
// The choice is kept in monsterlab.ini ([game] path). The settings screen's "Game" page uses the
// same dialogs and the same check. Nothing of the disc is copied.
#ifdef _WIN32
#include <windows.h>
#include <commdlg.h>
#include <shlobj.h>
#include <d3d11.h>
#include <stdio.h>
#include <string.h>

#include "imgui.h"
#include "port/port_theme.h"
#include "backends/imgui_impl_dx11.h"
#include "backends/imgui_impl_win32.h"
#include "port/port.h"

#pragma comment(lib, "comdlg32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "d3d11.lib")

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL PortGfxSaveTexture(ID3D11Device* dev, ID3D11DeviceContext* ctx, ID3D11Texture2D* tex, u32 w, u32 h, const char* path);

// Is this the player's Monster Lab: a disc image, or a folder with the extracted disc (sys\main.dol, files\)?
int PortGameCheck(const char* path, char* why, u32 n) {
    DWORD a = GetFileAttributesA(path);
    if (a == INVALID_FILE_ATTRIBUTES) { snprintf(why, n, "It is not there: %s", path); return PORT_DISC_NO_FILE; }
    if (!(a & FILE_ATTRIBUTE_DIRECTORY)) return PortDiscCheck(path, why, n);
    char probe[MAX_PATH + 32];
    snprintf(probe, sizeof(probe), "%s\\sys\\main.dol", path);
    DWORD dol = GetFileAttributesA(probe);
    snprintf(probe, sizeof(probe), "%s\\files", path);
    DWORD files = GetFileAttributesA(probe);
    if (dol == INVALID_FILE_ATTRIBUTES || (dol & FILE_ATTRIBUTE_DIRECTORY) || files == INVALID_FILE_ATTRIBUTES || !(files & FILE_ATTRIBUTE_DIRECTORY)) {
        snprintf(why, n, "This folder is not an extracted Wii disc: it needs sys\\main.dol and a files folder.");
        return PORT_DISC_NOT_WII;
    }
    // Dolphin writes the disc header next to main.dol: the same check as for an image, when it is there.
    snprintf(probe, sizeof(probe), "%s\\sys\\boot.bin", path);
    if (GetFileAttributesA(probe) != INVALID_FILE_ATTRIBUTES) {
        int r = PortDiscCheck(probe, why, n);
        if (r != PORT_DISC_OK) return r;
    }
    snprintf(why, n, "Monster Lab (extracted disc)");
    return PORT_DISC_OK;
}

BOOL PortPickFile(HWND owner, char* out, u32 n) {
    OPENFILENAMEA o = {};
    o.lStructSize = sizeof(o);
    o.hwndOwner = owner;
    o.lpstrFilter = "Wii disc images (*.iso, *.wbfs, *.rvz)\0*.iso;*.wbfs;*.rvz\0All files\0*.*\0";
    o.lpstrFile = out;
    o.nMaxFile = n;
    o.lpstrTitle = "Choose your Monster Lab disc image";
    o.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR | OFN_HIDEREADONLY;   // the game finds its files from the current folder
    out[0] = 0;
    return GetOpenFileNameA(&o) != 0;
}

BOOL PortPickFolder(HWND owner, char* out, u32 n) {
    static BOOL com;
    if (!com) { CoInitializeEx(NULL, COINIT_APARTMENTTHREADED); com = TRUE; }
    BROWSEINFOA b = {};
    b.hwndOwner = owner;
    b.lpszTitle = "Choose the folder with your extracted Monster Lab disc (it holds sys and files)";
    b.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE | BIF_NONEWFOLDERBUTTON;
    PIDLIST_ABSOLUTE id = SHBrowseForFolderA(&b);
    if (!id) return FALSE;
    char path[MAX_PATH];
    BOOL ok = SHGetPathFromIDListA(id, path) && strlen(path) < n;
    CoTaskMemFree(id);
    if (ok) strcpy(out, path);
    return ok;
}

// ------------------------------------------------------------------ the screen
struct Picker {
    char path[MAX_PATH];
    char why[320];
    int  verdict;              // PORT_DISC_*, -1 = nothing picked yet
    BOOL start, quit;
    HWND wnd;
};

static void Choose(Picker* p, BOOL folder) {
    char path[MAX_PATH];
    if (!(folder ? PortPickFolder(p->wnd, path, sizeof(path)) : PortPickFile(p->wnd, path, sizeof(path)))) return;
    snprintf(p->path, sizeof(p->path), "%s", path);
    p->verdict = PortGameCheck(p->path, p->why, sizeof(p->why));
}

static void Build(Picker* p, f32 w, f32 h) {
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(w, h));
    ImGui::Begin("picker", NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ThBackdrop(dl, ImVec2(0, 0), ImVec2(w, h));
    DrawLogo(dl, ImVec2(26, 20), (f32)ImGui::GetTime(), "P C   P O R T");
    ImGui::SetCursorPosY(118);
    BOOL ok = p->verdict == PORT_DISC_OK;
    ImGui::PushFont(ThBold(), 20);
    ImGui::TextUnformatted("Welcome to the lab");
    ImGui::PopFont();
    Wrapped(kText, "To play, this port needs your own copy of Monster Lab for Wii (the European release, RM7P4F). "
                   "Choose your disc image (.iso, .wbfs or .rvz), or the folder of a disc you extracted.");
    Wrapped(kDim, "Nothing is copied or changed; the choice is remembered in monsterlab.ini.");
    ImGui::Spacing(); ImGui::Spacing();
    if (ok ? IconButton("disc", ICON_DISC, "Choose another disc image...") : GreenButton("Choose disc image...")) Choose(p, FALSE);
    Tip("A disc image of your own copy: .iso, .wbfs or .rvz. It is only read, never changed.");
    ImGui::SameLine();
    if (IconButton("folder", ICON_FOLDER, "Use an extracted folder...")) Choose(p, TRUE);
    Tip("The folder of a disc you extracted (the one that holds sys and files).");
    ImGui::Spacing(); ImGui::Spacing();
    if (p->path[0]) {
        const ImVec2 at = ImGui::GetCursorScreenPos();
        DrawIcon(dl, ok ? ICON_CHECK : ICON_WARN, ImVec2(at.x + 11, at.y + 11), 20, Col(ok ? kGreen : kCopper));
        ImGui::SetCursorScreenPos(ImVec2(at.x + 32, at.y));
        ImGui::BeginGroup();
        ImGui::PushTextWrapPos(0.0f);
        if (p->why[0]) ImGui::TextColored(ok ? kText : kCopper, "%s", p->why);
        ImGui::TextDisabled("%s", p->path);
        ImGui::PopTextWrapPos();
        ImGui::EndGroup();
    }
    ImGui::SetCursorPosY(h - ImGui::GetFrameHeightWithSpacing() - ImGui::GetStyle().WindowPadding.y);
    ImGui::BeginDisabled(!ok);
    if (GreenButton("Start the game", ImVec2(180, 0))) p->start = TRUE;
    ImGui::EndDisabled();
    Tip(ok ? "Starts Monster Lab." : "Choose your disc first.");
    ImGui::SameLine();
    if (ImGui::Button("Quit", ImVec2(90, 0))) p->quit = TRUE;
    ImGui::End();
}

// ------------------------------------------------------------------ a window of its own, drawn with Dear ImGui
// The first-run screen and the launcher (port_launcher.cpp) both run here, before the game's own window exists.
static PortGuiWindow* sWin;
static HWND sWinWnd;
static ID3D11Device* sWinDev;
HWND PortGuiWindowHandle(void) { return sWinWnd; }
ID3D11Device* PortGuiWindowDevice(void) { return sWinDev; }

static LRESULT CALLBACK GuiWindowProc(HWND w, UINT m, WPARAM wp, LPARAM lp) {
    if (ImGui_ImplWin32_WndProcHandler(w, m, wp, lp)) return 1;
    if (m == WM_CLOSE && sWin) { sWin->closed = TRUE; return 0; }
    if (m == WM_GETMINMAXINFO && sWin && sWin->minW) {     // never smaller than the layout was made for
        MINMAXINFO* mm = (MINMAXINFO*)lp;
        mm->ptMinTrackSize.x = sWin->minW; mm->ptMinTrackSize.y = sWin->minH;
        return 0;
    }
    return DefWindowProcA(w, m, wp, lp);
}

static void ReleaseTarget(ID3D11Texture2D** target, ID3D11RenderTargetView** rtv) {
    if (*rtv) { (*rtv)->Release(); *rtv = NULL; }
    if (*target) { (*target)->Release(); *target = NULL; }
}

BOOL PortGuiWindowRun(PortGuiWindow* d) {
    d->closed = FALSE;
    sWin = d;
    HWND wnd = NULL;
    HINSTANCE inst = GetModuleHandleA(NULL);
    if (!d->shot) {
        WNDCLASSA wc = {};
        wc.lpfnWndProc = GuiWindowProc;
        wc.hInstance = inst;
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.lpszClassName = d->cls;
        RegisterClassA(&wc);
        DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | (d->resizable ? WS_THICKFRAME | WS_MAXIMIZEBOX : 0);
        RECT r = {0, 0, d->w, d->h};
        AdjustWindowRect(&r, style, FALSE);
        int ww = r.right - r.left, wh = r.bottom - r.top;
        if (d->resizable) { d->minW = ww; d->minH = wh; }
        RECT work;                                           // centred on the monitor's work area
        SystemParametersInfoA(SPI_GETWORKAREA, 0, &work, 0);
        int x = work.left + ((work.right - work.left) - ww) / 2, y = work.top + ((work.bottom - work.top) - wh) / 2;
        wnd = CreateWindowA(wc.lpszClassName, d->title, style, x < work.left ? work.left : x, y < work.top ? work.top : y,
                            ww, wh, NULL, NULL, inst, NULL);
        if (!wnd) { sWin = NULL; return FALSE; }
    }
    sWinWnd = wnd;
    ID3D11Device* dev = NULL;
    ID3D11DeviceContext* ctx = NULL;
    IDXGISwapChain* swap = NULL;
    ID3D11Texture2D* target = NULL;
    ID3D11RenderTargetView* rtv = NULL;
    static const D3D_DRIVER_TYPE kDrivers[2] = {D3D_DRIVER_TYPE_HARDWARE, D3D_DRIVER_TYPE_WARP};
    HRESULT hr = E_FAIL;
    for (int i = 0; i < 2 && FAILED(hr); i++) {
        if (wnd) {
            DXGI_SWAP_CHAIN_DESC sd = {};
            sd.BufferCount = 2; sd.BufferDesc.Width = d->w; sd.BufferDesc.Height = d->h; sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
            sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT; sd.OutputWindow = wnd; sd.SampleDesc.Count = 1; sd.Windowed = TRUE;
            hr = D3D11CreateDeviceAndSwapChain(NULL, kDrivers[i], NULL, 0, NULL, 0, D3D11_SDK_VERSION, &sd, &swap, &dev, NULL, &ctx);
        } else {
            hr = D3D11CreateDevice(NULL, kDrivers[i], NULL, 0, NULL, 0, D3D11_SDK_VERSION, &dev, NULL, &ctx);
        }
    }
    u32 tw = (u32)d->w, th = (u32)d->h;
    if (SUCCEEDED(hr)) {
        if (swap) {
            swap->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&target);
        } else {
            D3D11_TEXTURE2D_DESC td = {};
            td.Width = tw; td.Height = th; td.MipLevels = 1; td.ArraySize = 1; td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
            td.SampleDesc.Count = 1; td.BindFlags = D3D11_BIND_RENDER_TARGET;
            dev->CreateTexture2D(&td, NULL, &target);
        }
        if (target) dev->CreateRenderTargetView(target, NULL, &rtv);
    }
    sWinDev = dev;
    BOOL ran = FALSE;
    if (rtv) {
        ran = TRUE;
        ImGuiContext* before = ImGui::GetCurrentContext();
        ImGuiContext* gui = ImGui::CreateContext();
        ImGui::SetCurrentContext(gui);
        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = NULL;
        if (d->setup) d->setup(d->ctx);
        if (wnd) { ImGui_ImplWin32_Init(wnd); ShowWindow(wnd, SW_SHOW); }
        ImGui_ImplDX11_Init(dev, ctx);
        for (int frame = 0; !d->closed; frame++) {
            if (wnd) {
                MSG msg;
                while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) { TranslateMessage(&msg); DispatchMessageA(&msg); }
                if (IsIconic(wnd)) { Sleep(30); continue; }
                RECT rc;
                GetClientRect(wnd, &rc);
                if (swap && rc.right > 0 && rc.bottom > 0 && ((u32)rc.right != tw || (u32)rc.bottom != th)) {   // resized
                    ReleaseTarget(&target, &rtv);
                    tw = (u32)rc.right; th = (u32)rc.bottom;
                    swap->ResizeBuffers(0, tw, th, DXGI_FORMAT_UNKNOWN, 0);
                    swap->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&target);
                    if (target) dev->CreateRenderTargetView(target, NULL, &rtv);
                    if (!rtv) break;
                }
                ImGui_ImplWin32_NewFrame();
            } else {
                io.DisplaySize = ImVec2((f32)tw, (f32)th);
                io.DeltaTime = 1.0f / 60.0f;
            }
            ImGui_ImplDX11_NewFrame();
            ImGui::NewFrame();
            BOOL more = d->frame(d->ctx, io.DisplaySize.x, io.DisplaySize.y);
            ImGui::Render();
            ctx->OMSetRenderTargets(1, &rtv, NULL);
            ctx->ClearRenderTargetView(rtv, d->clear);
            ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
            if (swap) swap->Present(1, 0);
            else if (frame >= (d->shotFrame > 2 ? d->shotFrame : 2)) {   // the layout has settled by the third frame
                ctx->OMSetRenderTargets(0, NULL, NULL);
                if (!PortGfxSaveTexture(dev, ctx, target, tw, th, d->shot)) fprintf(stderr, "[port] cannot write %s\n", d->shot);
                break;
            }
            if (!more) break;
        }
        if (d->teardown) d->teardown(d->ctx);
        ImGui_ImplDX11_Shutdown();
        if (wnd) ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext(gui);
        ImGui::SetCurrentContext(before);
    }
    ReleaseTarget(&target, &rtv);
    if (swap) swap->Release();
    if (ctx) ctx->Release();
    if (dev) dev->Release();
    if (wnd) { DestroyWindow(wnd); UnregisterClassA(d->cls, inst); }
    sWin = NULL; sWinWnd = NULL; sWinDev = NULL;
    return ran;
}

static void PickerSetup(void*) {
    ThFonts(18.0f);
    ThApply(true);
    ImGui::GetStyle().WindowPadding = ImVec2(28, 22);
}

static BOOL PickerFrame(void* ctx, f32 w, f32 h) {
    Picker* p = (Picker*)ctx;
    p->wnd = PortGuiWindowHandle();
    Build(p, w, h);
    return !p->start && !p->quit;
}

// Shows the screen until the player starts with a good choice (TRUE, the path in out) or quits.
// note: a line to show first (why the saved disc is not used), path: a choice to show checked already.
// With shot, nothing is shown: the screen is drawn once into that PNG (tests) and FALSE comes back.
BOOL PortPickerRun(const char* note, const char* path, char* out, u32 n, const char* shot) {
    Picker p = {};
    p.verdict = -1;
    if (note) snprintf(p.why, sizeof(p.why), "%s", note);
    if (path && path[0]) {
        snprintf(p.path, sizeof(p.path), "%s", path);
        p.verdict = PortGameCheck(p.path, p.why, sizeof(p.why));
    }
    PortGuiWindow win = {};
    win.title = "Monster Lab (PC port)"; win.cls = "MonsterLabPicker";
    win.w = 860; win.h = 440;
    win.clear[0] = 0.06f; win.clear[1] = 0.06f; win.clear[2] = 0.07f; win.clear[3] = 1.0f;
    win.setup = PickerSetup; win.frame = PickerFrame; win.ctx = &p; win.shot = shot;
    PortGuiWindowRun(&win);
    if (win.closed || !p.start || p.verdict != PORT_DISC_OK || strlen(p.path) >= n) return FALSE;
    strcpy(out, p.path);
    return TRUE;
}

// Folder verdicts on folders made here (no game data).
int PortSelfTestPicker(void) {
    int fails = 0;
    char base[MAX_PATH + 64], path[MAX_PATH + 96], why[320];
    DWORD n = GetTempPathA(MAX_PATH, base);
    snprintf(base + n, sizeof(base) - n, "monsterlab_selftest_%lu", GetCurrentProcessId());
    CreateDirectoryA(base, NULL);
    if (PortGameCheck(base, why, sizeof(why)) != PORT_DISC_NOT_WII) { PortLog("selftest picker: an empty folder was accepted: %s", why); fails++; }
    snprintf(path, sizeof(path), "%s\\sys", base); CreateDirectoryA(path, NULL);
    snprintf(path, sizeof(path), "%s\\files", base); CreateDirectoryA(path, NULL);
    snprintf(path, sizeof(path), "%s\\sys\\main.dol", base);
    FILE* f = fopen(path, "wb");
    if (f) { fputs("not a real executable", f); fclose(f); }
    if (PortGameCheck(base, why, sizeof(why)) != PORT_DISC_OK) { PortLog("selftest picker: a folder with sys\\main.dol and files was refused: %s", why); fails++; }
    // A header beside main.dol that names another game.
    char boot[MAX_PATH + 96];
    snprintf(boot, sizeof(boot), "%s\\sys\\boot.bin", base);
    f = fopen(boot, "wb");
    if (f) {
        u8 hdr[0x60] = {};
        memcpy(hdr, "RSPE01", 6); hdr[0x18] = 0x5D; hdr[0x19] = 0x1C; hdr[0x1A] = 0x9E; hdr[0x1B] = 0xA3;
        fwrite(hdr, 1, sizeof(hdr), f); fclose(f);
    }
    if (PortGameCheck(base, why, sizeof(why)) != PORT_DISC_WRONG_GAME) { PortLog("selftest picker: a folder of another game was accepted: %s", why); fails++; }
    DeleteFileA(boot); DeleteFileA(path);
    snprintf(path, sizeof(path), "%s\\sys", base); RemoveDirectoryA(path);
    snprintf(path, sizeof(path), "%s\\files", base); RemoveDirectoryA(path);
    RemoveDirectoryA(base);
    if (PortGameCheck(base, why, sizeof(why)) != PORT_DISC_NO_FILE) { PortLog("selftest picker: a missing folder was accepted"); fails++; }
    if (!fails) PortLog("selftest picker: ok (folder check)");
    return fails;
}
#endif
