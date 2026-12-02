# MSB Bedrock

Independent native LeviLauncher reimplementation inspired by the scripting goals of JDR's MSB. It aims to provide a sandboxed Luau runtime and a Roblox-style compatibility layer for Minecraft Bedrock on Android.

> **Status: early foundation.** This is not yet a complete JDR's MSB port. The initial milestone establishes a native mod lifecycle, Luau sandbox, script discovery, LeviLauncher package, and automated ARM64 build. Minecraft world/entity APIs require version-specific adapters and testing against the exact Bedrock runtime.

## Architecture

JDR's MSB is a Java/NeoForge mod for Minecraft Java 1.21.1. Its public description identifies Cobalt as its Lua 5.1/Luau JVM interpreter. Bedrock on Android uses a different native engine and LeviLauncher loads native mods; a Java JAR cannot simply be renamed or loaded as a Bedrock mod.

- [preloader-android](https://github.com/LiteLDev/preloader-android): native LeviLauncher lifecycle and mod-menu API.
- [Luau](https://github.com/luau-lang/luau): native script VM.
- [BedrockTools](https://github.com/QYCottage/BedrockTools): reference for LeviLauncher packaging and Android build workflow.

No JDR source code or proprietary binary is copied here. Roblox-style APIs are independently implemented. JDR's MSB is marked All Rights Reserved on CurseForge; do not redistribute its source or assets without the applicable license/permission.

## Milestones

- [x] Native LeviLauncher PL_REGISTER_MOD entry point.
- [x] Luau VM integration and per-script sandbox.
- [x] Script discovery from the mod's writable data directory.
- [x] Mod-menu toggle and Android logging.
- [x] .levipack packaging and GitHub Actions ARM64 build.
- [ ] Roblox-compatible value types and object model.
- [ ] Minecraft player/world/entity adapters.
- [ ] Multiplayer permission model and server-authoritative execution.
- [ ] In-game editor / console UI.
- [ ] Runtime tests on current LeviLauncher + Minecraft.

## Build

GitHub Actions builds arm64-v8a using Android NDK r28c. Push to main or manually run **Build LeviPack**. The workflow uploads MSBBedrock.levipack. A version tag such as v0.1.0 publishes the package as a GitHub Release asset.

## Install and scripts

1. Install a LeviLauncher build compatible with your Minecraft version.
2. Download MSBBedrock.levipack from a successful Actions run or GitHub Release.
3. Import and enable the package in LeviLauncher.
4. Put .lua / .luau scripts in the mod's writable scripts/ directory.
5. Enable **MSB Runtime** in the mod menu. Scripts load on enable/reload.

The writable folder is supplied by LeviLauncher at runtime and can vary by launcher version. Check Android log tag MSB-Bedrock for output and errors.

## Security and compatibility

Scripts run in Luau, not as shell commands. Filesystem, process, package-loading, and debug libraries are not opened in the script VM. This initial sandbox is not a security certification; do not run untrusted scripts before a full audit. The first milestone does not expose unrestricted server execution or bypass server permissions.

The initial manifest follows the BedrockTools current metadata baseline (1.26.6X.X) and ARM64 Android. This is a compatibility target, not a claim that every future Minecraft build has been tested. Version-specific game hooks must be verified before enabling gameplay APIs.

## Licensing

This is an independent implementation. See THIRD_PARTY_NOTICES.md. Luau is MIT-licensed. BedrockTools' checked-in LICENSE file is MIT-licensed (its README currently contains an inconsistent GPL-3.0 statement).
