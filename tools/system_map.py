#!/usr/bin/env python3
"""Plan for the per-system file tidy-up: which system file each grab-bag function belongs to.

    python tools/system_map.py [--max-gap 0x3000] [--system NAME] [--names]   counts, or the names of one system

A function gets its system from tools/system_assign.txt (functions placed by who calls them) or from its name (rules below). A function without a rule (an `fn_` name, a `Get`/`Set`
accessor) inherits the system of its neighbours when the nearest named function before it and the nearest one after it
are of the same system and no more than --max-gap bytes apart: the original object files were contiguous in the
address space. `tools/move_funcs.py --list` supplies the grab-bag functions.
"""
import argparse
import bisect
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

RULES = [   # (system, regex on the function name), first match wins
    ('f_render', r'^(Rend[A-Z_]|DisplayList_|GX_|View_|Image_|BumpPool_)'), ('f_movie', r'^(Movie|Subtitles)_'),
    ('f_screenfx', r'^(Fader_|ColorRampFade|Beam_|DebugDraw)'), ('f_gesture', r'^[A-Za-z0-9]*(Recognizer|Detector)_'),
    ('f_homemenu', r'^Home(Menu|Button)'), ('f_dvd', r'^Dvd'), ('f_text', r'^(StringTable|TextVar_)'), ('f_memory', r'^Mem[A-Z]'),
    ('f_model', r'^(RenderObjectModel_|AttachedEffects_)'), ('f_collision', r'^SegmentVs'), ('f_fsm', r'^FSMState_'),
    ('f_camera', r'^FreeLookCamera'), ('f_spiritdrums', r'^XSpiritDrum'), ('f_scenegraph', r'^Sg_'), ('f_track', r'^SegmentRing_'),
    ('f_objdb', r'^ObjDb'), ('f_noderef', r'^NodeRef_'), ('f_checkpoint', r'^Checkpoint'), ('f_wiiselector', r'^WiiSelector'),
    ('f_entername', r'^EnterName_'), ('f_partsbook', r'^PartsBook_'),
    ('f_datastore', r'^DS_'), ('f_entity', r'^Entity_'), ('f_framefx', r'^FrameFx'), ('f_wiidriver', r'^WiiDriver_'),
    ('f_collision', r'^CollisionPrimitive_'), ('f_particle', r'^Particle(Def|Emitter|System)?_'), ('f_gesturetest', r'^GestureTest'),
    ('f_fsm', r'^FSM_'), ('f_scenegraph', r'^Sg[A-Z]'), ('f_anim', r'^Anim[A-Z]'), ('f_texture', r'^Texture'),
    ('f_part', r'^(PartInfo|Part_|PartSet|PartGet)'), ('f_animatedprop', r'^CIAnimatedProp'), ('f_camera', r'^(Camera|GameCamera)'),
    ('f_vecmath', r'^(Vec[234]|Mtx|Mat33|Mat34|Quat)'),
    ('battle_ai', r'^(AiSelection|BattleAi)'),
    ('combat_hud', r'^(CombatHud|CombatHUD|CombatOMatic|CombatPart)'),
    ('matchup', r'^Matchup'),
    ('battle', r'^(Battle|Fighter|Round|Choice|Reaction|Ability|Limb|CancelBattle|Damage|Combat)'),
    ('quest', r'^(Quest|Badge)'),
    ('save', r'^Save'),
    ('session', r'^Session'),
    ('audio', r'^(Audio|Sound|Music|PlaySound|Sfx|Voice|SoundBank)'),
    ('conversation', r'^(Conversation|Dialog|Speech|Convo)'),
    ('character', r'^(Character|character|AiCharacter|AiGoal|Ai[A-Z_])'),
    ('f_stitching', r'^Stitching'),
    ('f_track', r'^(Track|DistanceTrack|LineTrack|PathTrack)'), ('f_experiment', r'^Experiment(Base|Mgr)'),
    ('f_growjuice', r'^Grow'),
    ('f_reactorleak', r'^Reactor(Leak|Heart)'), ('f_astralrift', r'^Astral'), ('f_castlesaw', r'^(CastleSaw|Saw(Blade|Path|Track|Obstacle))'),
    ('f_robotevolution', r'^RobotEvolution'),
    ('f_brazier', r'^Brazier'),
    ('f_welding', r'^(Welding|Weld|StartWeldLight|StopWeldLight)'),
    ('minigame', r'^(minigame|Minigame|CatchMinigame|CatchObject|DiggingChallenge|SkullPuzzle|Challenge|ChallengeGame|StartChallenge|StopChallenge|ShowChallenge|SetChallenge|SetupChallenge|SetFinalChallenge|ShowCompletePuzzle|RegisterPuzzle|Puzzle|Brain|Pumpkin|Aim)'),
    ('lab', r'^(Lab|Igor|IGOR|Recipes|Ingredient|Brazier|Reactor|Inventory|Grow|Robot|Welding|Weld|Digging|Troublescope)'),
    ('map', r'^(World|Zone|Path|Level|Teleport|Travel|Map|Waypoint)'),
    ('f_bugcatch', r'^BugCatch'),
    ('f_tomatoslap', r'^TomatoSlap'),
    ('f_spiritdrums', r'^SpiritDrums'),
    ('f_dropcatch', r'^DropCatch'),
    ('f_scrub', r'^Scrub'),
    ('f_gemmining', r'^(GemMining|Pickaxe|Gem_)'),
    ('f_chestsmash', r'^ChestSmash'),
    ('f_fieldrepair', r'^FieldRepair'),
    ('f_armwrestle', r'^ArmWrestle'),
    ('f_inputstage', r'^InputStage'),
    ('f_prop', r'^Prop_'),
    ('f_triggerzone', r'^TriggerZone'),
    ('f_spawntable', r'^SpawnTable'),
    ('f_options', r'^(SetOptions|GetOptions|IncOptions|DecOptions)'),
    ('f_friends', r'^Friend'),
    ('f_eventmgr', r'^EventMgr'),
    ('f_projectile', r'^Projectile'),
    ('f_mysticbrew', r'^MysticBrew'),
    ('f_instructions', r'^Instructions'),
    ('f_debugaction', r'^DebugAction'),
    ('f_lightningtower', r'^(LT_|LightningTower|SpawnLightning)'),
    ('ui_screen', r'^UIScreen'),
    ('ui_rendermodule', r'^UIRenderModule'),
    ('ui_activationgrid', r'^UIActivationGrid'),
    ('ui_soundlist', r'^UISoundList'),
    ('ui_engine', r'^UIEngine'),
    ('ui_hashtree', r'^UIHashTree'),
    ('ui_reapfont', r'^UIReapFont'),
    ('ui_rffont', r'^UIRfFont'),
    ('ui_event', r'^UIEvent'),
    ('ui_assetmgr', r'^UIAssetMgr'),
    ('ui_element', r'^UIElement'), ('ui_grid', r'^UIGrid'), ('ui_slider', r'^UISlider'), ('ui_text', r'^UIText'),
    ('ui_image', r'^UIImage'), ('ui_slideshow', r'^UISlideshow'), ('ui_particle', r'^UIParticleEffect'),
    ('ui_animplayer', r'^UIAnimPlayer'), ('ui_entity', r'^UIEntity'), ('ui_model', r'^UIModel'), ('ui_graphic', r'^UIGraphic'),
    ('ui', r'^(UI|U[A-Z]|Hud|Screen|Font|Menu|Widget|Popup)'),
    ('f_castlesaw', r'^(Buzzsaw|PlaceSaw)'), ('f_camera', r'^(CIFixed|CITrack|CIDirection|CIDynamic|OffsetCamera|FollowCamera|EntityCamera)'),
    ('f_rumble', r'^(Rumble|StartRumble|TimedRumble|PauseRumble|IsRumbling)'),
    ('f_collision', r'^(RayVs|OBBox|BoxBox|PointVs|SphereGraph|CollisionShape|RayQuery|RayHit|PhysicsBod)'),
    ('f_effects', r'^(Effect|ParticleEffect|SpawnEffect)'), ('f_tasks', r'^([A-Za-z0-9]*Task(_|$|List)|(Shader|Mesh)[A-Za-z]*OverlayAlpha)'),
    ('f_scripting', r'^(Script[A-Z_]|RegisterScriptFunc)'), ('f_vecmath', r'^Scalar'),
    ('f_render', r'^(Video(GX|Is|Get|Mode)|ColorTable|ColorRgb|ColorHsv|Fog|Palette|Frustum|YuyvRow|LightFog|PassState)'),
    ('f_model', r'^RenderObject'), ('f_entity', r'^Entity[A-Z]'), ('f_flow', r'^GameFlow'), ('f_memory', r'^(Heap|NodePool|FixedPool)'),
]
NAME_ONLY = {s for s, _ in RULES if s.startswith(('ui_', 'f_'))}   # per-class UI files: by name only, no neighbour inheritance
FILES = {   # system -> destination file (existing system files are reused)
    'f_rumble': 'src/engine/rumble.cpp', 'f_effects': 'src/engine/effects.cpp', 'f_tasks': 'src/game/tasks.cpp',
    'f_scripting': 'src/game/scripting.cpp', 'f_flow': 'src/game/game_flow.cpp', 'f_netplay': 'src/game/netplay.cpp',
    'f_render': 'src/engine/render.cpp', 'f_movie': 'src/engine/movie.cpp', 'f_screenfx': 'src/engine/screenfx.cpp',
    'f_gesture': 'src/game/gestures.cpp', 'f_homemenu': 'src/game/homemenu.cpp', 'f_dvd': 'src/engine/dvdstream.cpp',
    'f_text': 'src/game/stringtable.cpp', 'f_memory': 'src/engine/memory.cpp', 'f_model': 'src/engine/model.cpp',
    'f_objdb': 'src/game/objdb.cpp', 'f_noderef': 'src/game/noderef.cpp', 'f_checkpoint': 'src/game/checkpoint.cpp',
    'f_wiiselector': 'src/game/wiiselector.cpp', 'f_entername': 'src/game/entername.cpp', 'f_partsbook': 'src/game/partsbook.cpp',
    'f_script_api': 'src/game/script_api.cpp',
    'f_datastore': 'src/game/datastore.cpp',
    'f_entity': 'src/game/entity.cpp',
    'f_framefx': 'src/engine/framefx.cpp',
    'f_wiidriver': 'src/engine/wiidriver.cpp',
    'f_collision': 'src/engine/collision.cpp',
    'f_particle': 'src/engine/particle.cpp',
    'f_gesturetest': 'src/game/gesturetest.cpp',
    'f_fsm': 'src/game/fsm.cpp',
    'f_scenegraph': 'src/engine/scenegraph.cpp',
    'f_anim': 'src/engine/anim.cpp',
    'f_texture': 'src/engine/texture.cpp',
    'f_part': 'src/game/part.cpp',
    'f_animatedprop': 'src/game/animatedprop.cpp',
    'f_camera': 'src/game/camera.cpp',
    'f_vecmath': 'src/engine/vecmath.cpp',
    'battle': 'src/game/battle.cpp', 'battle_ai': 'src/game/battle_ai.cpp', 'combat_hud': 'src/game/combat_hud.cpp',
    'matchup': 'src/game/matchup.cpp', 'save': 'src/game/save.cpp', 'session': 'src/game/session.cpp',
    'audio': 'src/game/audio.cpp', 'conversation': 'src/game/conversation.cpp', 'character': 'src/game/character.cpp',
    'lab': 'src/game/lab.cpp', 'minigame': 'src/game/minigame.cpp', 'map': 'src/game/map.cpp', 'ui': 'src/game/ui.cpp',
    'f_welding': 'src/game/welding.cpp',
    'f_brazier': 'src/game/brazier.cpp',
    'f_robotevolution': 'src/game/robotevolution.cpp',
    'f_growjuice': 'src/game/growjuice.cpp',
    'f_stitching': 'src/game/stitching.cpp',
    'f_track': 'src/game/track.cpp', 'f_experiment': 'src/game/experiment.cpp',
    'f_reactorleak': 'src/game/reactorleak.cpp', 'f_astralrift': 'src/game/astralrift.cpp', 'f_castlesaw': 'src/game/castlesaw.cpp',
    'f_bugcatch': 'src/game/bugcatch.cpp',
    'f_tomatoslap': 'src/game/tomatoslap.cpp',
    'f_spiritdrums': 'src/game/spiritdrums.cpp',
    'f_dropcatch': 'src/game/dropcatch.cpp',
    'f_scrub': 'src/game/scrub.cpp',
    'f_gemmining': 'src/game/gemmining.cpp',
    'f_chestsmash': 'src/game/chestsmash.cpp',
    'f_fieldrepair': 'src/game/fieldrepair.cpp',
    'f_armwrestle': 'src/game/armwrestle.cpp',
    'f_inputstage': 'src/game/inputstage.cpp',
    'f_prop': 'src/game/prop.cpp',
    'f_triggerzone': 'src/game/triggerzone.cpp',
    'f_spawntable': 'src/game/spawntable.cpp',
    'f_options': 'src/game/options.cpp',
    'f_friends': 'src/game/friends.cpp',
    'f_eventmgr': 'src/game/eventmgr.cpp',
    'f_projectile': 'src/game/projectile.cpp',
    'f_mysticbrew': 'src/game/mysticbrew.cpp',
    'f_instructions': 'src/game/instructions.cpp',
    'f_debugaction': 'src/game/debugaction.cpp',
    'f_lightningtower': 'src/game/lightningtower.cpp',
    'ui_screen': 'src/game/ui_screen.cpp',
    'ui_rendermodule': 'src/game/ui_rendermodule.cpp',
    'ui_activationgrid': 'src/game/ui_activationgrid.cpp',
    'ui_soundlist': 'src/game/ui_soundlist.cpp',
    'ui_engine': 'src/game/ui_engine.cpp',
    'ui_hashtree': 'src/game/ui_hashtree.cpp',
    'ui_reapfont': 'src/game/ui_reapfont.cpp',
    'ui_rffont': 'src/game/ui_rffont.cpp',
    'ui_event': 'src/game/ui_event.cpp',
    'ui_assetmgr': 'src/game/ui_assetmgr.cpp',
    'ui_element': 'src/game/ui_element.cpp', 'ui_grid': 'src/game/ui_grid.cpp', 'ui_slider': 'src/game/ui_slider.cpp',
    'ui_text': 'src/game/ui_text.cpp', 'ui_image': 'src/game/ui_image.cpp', 'ui_slideshow': 'src/game/ui_slideshow.cpp',
    'ui_particle': 'src/game/ui_particle.cpp', 'ui_animplayer': 'src/game/ui_animplayer.cpp', 'ui_entity': 'src/game/ui_entity.cpp',
    'ui_model': 'src/game/ui_model.cpp', 'ui_graphic': 'src/game/ui_graphic.cpp', 'quest': 'src/game/quest.cpp',
}


# Named functions without a name rule, by address: the script commands live together in one stretch of the original code.
ADDR_RULES = [('f_script_api', 0x800E4000, 0x80114000), ('f_lightningtower', 0x80018000, 0x80020000),
              ('conversation', 0x80050000, 0x80058000), ('f_experiment', 0x8006C000, 0x80078000),
              ('f_netplay', 0x80130000, 0x8014C000)]


def assigned():
    out = {}
    p = os.path.join(ROOT, 'tools', 'system_assign.txt')
    if os.path.exists(p):
        for l in open(p, encoding='utf-8'):
            if l.strip() and not l.startswith('#'):
                n, s = l.split()
                out[n] = s
    return out


ASSIGNED = assigned()


def label(name):
    if name in ASSIGNED:
        return ASSIGNED[name]
    for sysname, rx in RULES:
        if re.match(rx, name):
            return sysname
    return None


def symbols():
    out = []
    with open(os.path.join(ROOT, 'config', 'RM7P4F', 'symbols.txt'), encoding='utf-8') as f:
        for l in f:
            m = re.match(r'(\S+) = \.\w+:0x([0-9A-Fa-f]{8}); // type:function', l)
            if m:
                out.append((int(m.group(2), 16), m.group(1)))
    out.sort()
    return out


def plan(max_gap):
    syms = symbols()
    anchors = [(a, label(n)) for a, n in syms if label(n)]
    addrs = [a for a, _ in anchors]
    res = {}
    rows = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'move_funcs.py'), '--list'],
                          capture_output=True, text=True, cwd=ROOT).stdout.splitlines()
    for r in rows:
        f, addr, name, _ = r.split('\t')
        if addr == '-':
            continue
        a = int(addr, 16)
        own = label(name)
        if not own and not name.startswith(('fn_', 'lbl_')):
            own = next((s for s, lo, hi in ADDR_RULES if lo <= a < hi), None)
        if own:
            res[name] = (own, 'name', f)
            continue
        i = bisect.bisect_left(addrs, a)
        if 0 < i < len(anchors) and anchors[i - 1][1] not in NAME_ONLY and anchors[i - 1][1] == anchors[i][1] and addrs[i] - addrs[i - 1] <= max_gap:
            res[name] = (anchors[i - 1][1], 'near', f)
        else:
            res[name] = (None, '', f)
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--max-gap', type=lambda x: int(x, 0), default=0x3000)
    ap.add_argument('--system')
    ap.add_argument('--names', action='store_true')
    a = ap.parse_args()
    res = plan(a.max_gap)
    if a.system:
        for n, (s, why, f) in sorted(res.items()):
            if s == a.system:
                print(n)
        return
    cnt = {}
    for n, (s, why, f) in res.items():
        k = (s, why)
        cnt[k] = cnt.get(k, 0) + 1
    for (s, why), c in sorted(cnt.items(), key=lambda x: (str(x[0][0]), x[0][1])):
        print(f'{str(s):14} {why:5} {c}')


if __name__ == '__main__':
    main()
