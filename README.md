# cs.chrono POV plugin

Optional Windows x64 DLL for first-person Counter-Strike 2 demo playback, based
on [WangChuDi/advancedfx](https://github.com/WangChuDi/advancedfx) and
[AdvancedFX](https://github.com/advancedfx/advancedfx), with cs.chrono adaptations.

Includes POV HUD/radar, player voices, radio, damage/death feedback, rewards,
MVP music, pickup prompts and sound circles. Scoreboard and buy-menu replay are
optional. For offline demos only; do not join VAC-protected servers with HLAE.

## Build

Requires Visual Studio 2022 with Desktop development with C++, a Windows SDK,
and CMake 3.24+. The source release includes the required dependency files.
Run from the repository root:

```powershell
cmake -S pov_plugin -B build/pov-plugin -G "Visual Studio 17 2022" -A x64
cmake --build build/pov-plugin --config Release
cmake --install build/pov-plugin --config Release --component pov-plugin --prefix build/package
```

DLL output: `build/pov-plugin/Release/pov_plugin.dll`. Each release pairs the
binary ZIP with the exact source ZIP and SHA256SUMS.txt. RELEASE.json in the
binary package records its source revision, API version and DLL hash.
Dependency source revisions are retained in NOTICE.md.

## Use

Requires a compatible HLAE host implementing [POV Plugin API v1](pov_plugin/PovPluginApi.h).
The host supplies native-context/entity/cvar queries and frame/level/event
callbacks. The plugin does not work with an unmodified HLAE host. Inject the
host DLL and `pov_plugin.dll` through HLAE's repeated `-hookDllPath` arguments;
close CS2 before replacing either DLL.

```text
mirv_pov_plugin 1
mirv_pov_plugin status
mirv_pov_plugin 0
```

The main switch defaults to off. Optional replay: `mirv_pov_plugin setting
scoreboard 1` or `mirv_pov_plugin setting buymenu 1`. Independent effects use
`mirv_pov_debug_feature <name> 0|1`; names/defaults are in
`AfxHookSource2/MirvPovFeatures.h` in the source tree. Game updates may affect
individual native mechanisms; check the selected effects in a local demo.

## Host interface

The loader resolves `PovPlugin_GetApiV1` and checks both required table sizes.
Optional extensions go after the fixed v1 prefixes. The host owns voice message
delivery and demo queries. The pinned module subscribes with `SetVoiceHud` and
queues speaker slots for the game thread. Disabling the module removes the
subscription. The host can run without this module.

## Demo playback compatibility

Master off and level teardown restore the cvar values captured before the
overlay was enabled. The damage report prefers recorded round prestart or
start events and uses freeze end as a fallback for GOTV demos. Live GameRules
still determines when to show the report. Voice location can become ready
after localization initializes. Check master off/on, a second demo and
round-end feedback using the same host and DLL you plan to ship.

Grenade radio uses the observed player's team. By default, opposing throw calls
are muted and friendly throw calls play immediately at the thrower's position.
When the pawn is unavailable, playback falls back to a global voice. Grenade
effects, manual radio, bomb notices and player voice chat have separate paths.

The following switches take effect immediately. Both default to 1.

```text
mirv_pov_debug_feature mute_enemy_grenade_radio 0
mirv_pov_debug_feature replace_native_grenade_radio 0
```

The first switch permits native enemy calls. The second keeps native friendly
calls and waits up to 18 demo ticks for matching audio before filling a missing
call (300 ms when demo ticks are unavailable). Changing either switch clears
pending calls. To check playback, compare self and teammate throws, two quick
flashes, slow capture, a seek and a POV change with radar sound circles off.

Use the binary and source ZIPs for the same tag when testing a published
release. The development branch can contain fixes newer than that tag.

## License

The plugin is distributed under **AGPL-3.0-only**. Original cs.chrono contributions
have the additional [MIT permission](LICENSES/cs.chrono-MIT.txt); the public API
header and generic event converter are MIT. This does not relicense third-party
code or the combined plugin under MIT. Preserve [LICENSE](LICENSE),
[NOTICE.md](NOTICE.md), the license texts and original source copyright notices.
Attribution is also retained in [CREDITS.md](CREDITS.md).
