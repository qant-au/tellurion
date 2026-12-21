# Upstream Status

What in the macOS layer could go to the Recoil project, what already belongs
to someone else's pull request there, and what stays here. The layer should
get smaller over time: every change that lands upstream is one fewer to carry
through the next merge.

Pull request and issue numbers are on
[beyond-all-reason/RecoilEngine](https://github.com/beyond-all-reason/RecoilEngine)
unless a row says otherwise. States were read on 2026-12-21; re-read them
before acting on a row.

## Rules That Apply

- Upstream's `AI_POLICY.md`: disclose all AI use; AI-assisted pull requests
  only for accepted issues; fully verified by a person; no AI code for a
  platform you cannot test by hand.
- Upstream's `contributing.md`: work not covered by a ticket needs one, or a
  talk with the responsible developer, first. "Recoil is not just for BAR":
  no game-specific design in the engine. Small pull requests; pure refactor
  commits in front.
- A pull request must build on Linux amd64, Linux arm64 and Windows amd64.
  Upstream has no macOS CI job.
- A visible change needs a changelog snippet in `doc/pr-changelogs/`.
- Tabs in `*.cpp`, `*.h`, `*.lua` and CMake; the GPL header line on every
  source file.
- Mesa has its own rules for driver patches: a GitLab merge request by a
  person, subject and body within 75 columns, commit messages written by
  hand, AI help disclosed with an `Assisted-by:` or `Generated-by:` tag.

Upstream's macOS path is its own integration series: draft #3271 with its
child pull requests, tracked under issue #936. A second, larger
implementation of the same pieces will not be reviewed beside it. What this
repository can usefully give that series is testing on Apple hardware.

## Ours To Offer

Smallest and most independent first. Each needs an upstream issue before
code. We have opened none; several are now covered by other people's pull
requests, named in the Status column.

| Change | Files | Upstream | Status |
|---|---|---|---|
| Ignore capture devices in audio hot-plug events | `rts/System/SpringApp.cpp` | follow-up to merged #3340 | included in #3866 (open, fixes #3865); drop ours when it lands |
| TextureAtlas: null-check `GetTexID` and log why `Finalize` failed | `rts/Rendering/Textures/TextureAtlas.h`, `TextureAtlas.cpp` | #3757 (merged 2026-11-18) | the `GetTexID` guard is upstream and `CreateTexture` failures are already logged; only a failed `Allocate()` is still silent |
| Do not terminate on joinable ext threads at exit | branch `pr/extthreads-joinable-exit` | none | branch prepared; needs an issue, an upstream-style title, and credit to its original author. Upstream may ask for the cause (an `exit()` off the main thread) to be fixed |
| Resume music after a buffer underrun | `rts/System/Sound/OpenAL/MusicStream.cpp` | #3820 (tomjn, open) | in someone else's pull request |
| Sim: avoid undefined behaviour in the remaining float-to-short heading casts | `rts/System/SpringMath.inl` (`FloatToHeadingWrapped`), `rts/Sim/MoveTypes/HoverAirMoveType.cpp`, `rts/Sim/Path/IPathController.cpp`, `rts/Lua/LuaSyncedMoveCtrl.cpp`, `rts/Lua/LuaSyncedRead.cpp` | #3880 (eun-ice, open); precedent: merged #3342 | covered by #3880, which converts the same sites with `spring::SyncedFloatToShort` (same x86 result). Take #3880 when it merges and drop ours. The 2026.09.03 backport is on branch `test/pr3880-backport` |
| COB: give `SHIELD_POWER` a defined result outside `int` range | `rts/Sim/Units/Scripts/UnitScript.cpp` | issue #3421; #3818 (tomjn, open); #3880 | in other people's pull requests (#3880 uses `SyncedFloatToInt` here) |
| Restore shader uniforms before validating a re-linked program | `rts/Rendering/Shaders/Shader.cpp` | #3819 (tomjn, open) | in someone else's pull request |
| Add a `WindowTitle` setting | `rts/System/SpringApp.cpp` | none | not opened. Needs a changelog snippet |
| macOS: native message box; system font directories; the Local Network privacy message; the saved window size on HiDPI | `rts/System/Platform/Mac/MessageBox.cpp`, `rts/Rendering/Fonts/CFontTexture.cpp`, `rts/System/Net/Socket.cpp`, `rts/Rendering/GlobalRendering.cpp` | #3271 series | hold until that series settles, then offer as follow-ups |

Found while working on the layer, to report rather than to patch:

- streflop's double `expm1` and `cosh` return NaN near zero on every platform
  ([DETERMINISM.md](DETERMINISM.md), Known Limits).
- #3022 tests the GL version before it has been read, so its early return
  never fires. Fixed in this tree (it asks glad).
- #3272 and #3533 read GL state on every call (`gl.Rect` reads the polygon
  mode, each buffered block reads the bound vertex array and buffer). On a
  driver that runs GL on a worker thread such a read forces a
  synchronisation. Left as their authors wrote it.
- #3293 retries a send on `try_again`, which Windows never returns for a full
  send buffer (`would_block` there). Fixed in this tree, and checked on Windows
  11 on 2026-11-11 with `test/engine/System/Net/TestUDPSendBuffer.cpp`: a
  1-byte send buffer sending over Wi-Fi gave WSAEWOULDBLOCK (10035, while
  `try_again` is 1237) on 199,891 of 200,000 raw sends; through
  `UDPConnection` the retry ran once per flush (400 times, 399 then sent) and
  15,599 drops were counted. To the same machine Windows completes every send
  whatever the buffer size, so the test needs `UDP_SENDBUF_TARGET=<ip>:<port>`
  pointing at another host to fill a buffer.
- #3533 reads GL state while a display list is being compiled. In this tree
  the plain calls are recorded inside `gl.CreateList`.
- #3566: the decompression buffer was sized from unchecked header
  dimensions. Bounded in this tree.

- CircuitAI's `zk` branch bundles an AngelScript (2.36) that has no native
  calling convention for Apple arm64, so the AI library builds but aborts when
  it registers its first function. BARb's newer AngelScript is fine. This is
  for the CircuitAI project, not for Recoil. Fixed in this tree with [smallketchup82](https://github.com/smallketchup82)'s Apple arm64 AngelScript native calls (from [ZkMacOS](https://github.com/smallketchup82/ZkMacOS)),
  2026-11-11; it is his to offer upstream.
- On SIGTERM the engine's forced exit runs `exit()` off the main thread, and
  an AI library's static destructors then abort on threads that are still
  joinable. This is the cause behind the `pr/extthreads-joinable-exit` branch.

None of these has been posted upstream yet.

## Carried From Other People's Open Pull Requests

Not ours to submit. Each is carried with its author's name on the commit and
drops out of the layer when the tag that contains it is merged. Testing them
on a Mac and reporting the result on the pull request is the useful
contribution.

| Pull Request | Author | What It Is | State |
|---|---|---|---|
| #3276 | Vandomas | Do not hold the sound mutex while decoding sounds | open |
| #3293 | Vandomas | Never block the main thread on UDP sends | open |
| #3341 | Vandomas | `EdgeMoveWidth=0` disables edge scrolling | open |
| #3493 | leonseemann | macOS: hardware MAC address through IOKit | open |
| #3494 | leonseemann | LOS and radar textures uploaded through PBOs | open |
| #3516 | leonseemann | LuaVAO: primitive restart only for connected primitives | open |
| #3539 | leonseemann | Work around missing wireframe fill and geometry shaders on KosmicKrisp | open |
| #3540 | leonseemann | macOS keyboard fixes: dead keys, Command as Control, F11/Pause, AutoFill | open |
| #3542 | leonseemann | Orphan streamed render buffers once per frame | open |
| #3543 | leonseemann | Stream model uniforms through a persistently mapped buffer | open |
| #3545 | leonseemann | macOS: hidden symbol visibility, as on Linux | open |
| #3546 | leonseemann | macOS: write the crash stack trace and exit cleanly | open |
| #3566 | leonseemann | Decompress S3TC DDS textures that need generated mipmaps | open |
| #3022 | tomjn | Skip the legacy ARB extension check on GL 3.0 and newer | open |
| #3163 | tomjn | `--window` turns fullscreen off again | open |
| #3272 | tomjn | Rectangle outlines as line primitives | open |
| #3532 | tomjn | First-vertex provoking on KosmicKrisp | open |
| #3533 | tomjn | `gl.BeginEnd` blocks drawn with one `glDrawArrays` | open |
| #3537 | tomjn | Do not pump window events from the loading thread | open |
| #3551 to #3556 | tomjn | LuaVBO size limits and padding, StreamBuffer slot offsets and fence lifetime, the framebuffer restore after `gl.RenderToTexture`, archive fallback fonts | open |
| #3689 | tomjn | Check the FPCR on NEON in `good_fpu_control_registers` | open |
| #3694 | tomjn | QTPFS: do not read system components that were never created | open |
| #3695 | tomjn | LuaVBO: Lua errors instead of crashes on unusable buffers | open |
| #3700 | tomjn | Headless: do not decode S3O textures that are never drawn | open |
| #3615 | moss-orbit-9f339e | Headless builds report no GLSL or NPOT support | open |
| #3866 | moss-orbit-9f339e | Audio: stop the endless device reopen loop; also ignores capture devices in hot-plug events | open |
| #3777 | tomjn | macOS: render at Retina resolution with `MacRenderScale` | open |
| #3818 to #3820 | tomjn | `SHIELD_POWER` outside `int` range, shader uniforms after a re-link, music after a buffer underrun (all three from this layer) | open |
| #3870 | tomjn | Fall back from geometry shaders on KosmicKrisp, where they draw nothing | open |
| #3871 | tomjn | Target the M1 instruction set for GCC builds on Apple Silicon | open |
| #3880 | eun-ice | Synced float-to-int and integer overflow conversions that match x86 on every platform and compiler (covers our heading casts and `SHIELD_POWER`) | open; review asked for. Backport to 2026.09.03 on branch `test/pr3880-backport` |
| #3271 | tomjn | macOS integration branch (the GL 3.0 check and the DXT alpha fix came from it) | draft |

## Already Upstream

| Pull Request | What It Is | Where |
|---|---|---|
| #3342 | Float-to-short heading casts | in the current tag |
| #3289 | `views::enumerate` fallback for libc++ | in the current tag |
| #3290 | `testClampRad` undefined conversion | in the current tag |
| #3340 | Audio output closed when a device is added | merged |
| #3690 | macOS: the spinning-disk warning on every archive | merged; in 2026.11.01 and later (pre-releases). Ours drops when one of them is merged |
| #3691 | nv_dds: `flip_dxt5_alpha` wrote past the block (tomjn) | merged 2026-11-10; in 2026.11.01 and later (pre-releases) |
| #3631 | Log outside the texture pool mutex when saving a bitmap (moss-orbit-9f339e) | merged 2026-11-18; in 2026.11.03 and later (pre-releases). The carried commit drops when one of them is merged |
| #3757 | Lua texture atlas used before it is finalized (moss-orbit-9f339e); covers our `GetTexID` guard | merged 2026-11-18 (pre-releases) |

## Declined Upstream, Removed Here

| Pull Request | What It Was | Outcome |
|---|---|---|
| #3280 | Destroy loader-created objects on a failed load (destructor guards) | closed after a maintainer objected. Removed from this layer: a change upstream declines is not carried |

## Prepared Branches

| Branch | State |
|---|---|
| `pr/extthreads-joinable-exit` | the one to keep; see the table above |
| `pr/fastmath-sqrtf-decl` | do not open: #3046 (open) edits the same lines |
| `pr/mac-threading-solib` | do not open: #3044 (open) adds the same line |
| `pr/minizip-include-system` | do not open: draft #3160 contains the same change |

## Staying Downstream For Now

- **The present path, MetalFX upscaling and the window policy**
  (`rts/System/Platform/Mac/`). They are a different design from the EGL
  bridge in upstream's series (#3538). They stay here until that series
  lands; then the measurements and any follow-ups can be offered on top of it.
- **Test and support switches** (the environment variables in
  [BUILDING.md](BUILDING.md)). Upstream uses configuration keys and Tracy.
- **Packaging** (`packaging/`, `scripts/`, `message-config/`, the `Makefile`).
  It is a product, not engine code.

## Submodule Forks

| Submodule | Fork | What It Carries | Upstream |
|---|---|---|---|
| `tools/pr-downloader` | `qant-au/pr-downloader` | one commit: HTTP/1.1 for BAR's content network on macOS | not offered yet |
| `AI/Skirmish/BARb` | none: upstream's commit | nothing. The fork's one commit was redundant (upstream CircuitAI #140) and was dropped on 2026-11-10 | not applicable |
| `AI/Skirmish/CircuitAI` | `qant-au/CircuitAI` | one commit on upstream's `zk` pin, by smallketchup82: AngelScript native calls on Apple arm64 (replaced our build-only commit `ddfc8c3c` on 2026-11-11) | his to offer |

## Mesa Patches

The five files in `patches/mesa/`, against the pin in
[VERSIONS.md](VERSIONS.md). The numbers are kept from the original series of
nine, so they match the discussion in RecoilEngine #936. None has been
submitted to Mesa.

| Patch | Subject | Offer To Mesa? |
|---|---|---|
| 0003 | kosmickrisp: optionally zero-initialise device memory (`MESA_KK_ZERO_MEMORY`) | no: tomjn notes it hides a Recoil bug (a texture sampled before it is rendered to); the engine turns it on until that read is found |
| 0004 | kosmickrisp: log the loaded library path and version | no: for this bundle's own check |
| 0005 | kosmickrisp: `fillModeNonSolid` through Metal triangle fill mode | tomjn is filing it (wireframe with `glPolygonMode(GL_LINE)`) |
| 0006 | zink: try `@rpath/libvulkan.1.dylib` first | no: specific to an app bundle |
| 0007 | kosmickrisp: save and restore push-descriptor data and layout | tomjn is filing it (uniforms lost after a blit) |

Dropped on 2026-12-03 after tomjn's review in #936, each confirmed against
the 26.3.1 source: 0001 (poly scratch barrier: `poly_work_group_first_true`
already has a barrier before it writes scratch), 0002 (uploader bump state:
`kk_reset_cmd_buffer_internal` already clears it), 0008 (zink
`vertex_buffers_dirty`: no GL sequence reaches it) and 0009 (geometry heap
reset: the barrier KosmicKrisp issues at the end of every encoder already
orders it). The files are in git history.

## Before Approaching The Community

1. Do not open the three duplicate branches.
2. Test the open upstream macOS pull requests on this Mac and post the
   results on them.
3. Ask in #936 or #3271 what counts as an accepted issue for macOS work, and
   ask on #3421 before sending the `SHIELD_POWER` change.
4. Offer a working, tested Mac build and test capacity, not a competing
   merge.
