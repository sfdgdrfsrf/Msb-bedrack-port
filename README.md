# MSB Bedrock

Independent native LeviLauncher project for Minecraft Bedrock on Android. The goal is a Roblox-style scripting environment powered by Roblox's Luau language, with Bedrock-specific adapters.

> Status: experimental foundation. This is not a complete Roblox engine port or complete JDR's MSB port.

## Included
- Native LeviLauncher lifecycle and ARM64 packaging.
- Roblox Luau VM/compiler for .lua and .luau scripts.
- Optional legacy PUC Lua 5.1 interpreter for .lua51 scripts.
- Initial Roblox-style API subset: Vector3, CFrame, Color3, Instance, Workspace, Players, and game:GetService.
- In-game editor through the LeviLauncher mod menu's text configuration and a Run Luau overlay button.
- Optional BedrockTools runtime ABI bridge for read-only local-player and world-entity snapshots.
- A separate server-side HMAC-SHA256 request verifier with timestamp, nonce replay protection, payload limits, and an action allowlist (transport/server adapter not yet included).\n- Explicit capability checks that deny world mutation and server execution by default.
- Host-side unit tests and an in-game Luau smoke-test script.

## Scripts
Put .lua or .luau scripts in the mod's data/scripts directory to run them using Roblox Luau. Put pure Lua 5.1 scripts in the same folder with the .lua51 extension. Open MSB Runtime in the LeviLauncher mod menu, edit the Luau editor field, and tap Run Luau. Script output is written to Android logcat under MSB-Bedrock.

## Bedrock player adapter
The world adapter is optional and requires BedrockTools to be installed with a compatible libBedrockTools.so API. It reads the local player's name, position, and rotation, and refreshes a capped list of loaded actors every 20 ticks. Luau sees read-only snapshots through Players:GetPlayers() and workspace:GetChildren(). Without BedrockTools the Luau runtime and local object model still work, but live game state is unavailable.

## Multiplayer safety
This build does not pretend client-side code is server-authoritative. It grants local script execution, local-player reads, and client visuals. World mutation, remote server execution, and admin privileges are denied until a separately installed trusted server component and authenticated protocol exist. See docs/API_STATUS.md.

## Cobalt and CC:Tweaked
Cobalt is a Java implementation of Lua 5.2-ish, not a native Android C++ library. It is useful as a reference for sandbox/event design but cannot be linked into this native mod directly. This project embeds native Roblox Luau and a separate legacy Lua 5.1 runtime. CC:Tweaked is an architectural reference; its source is not copied.

## Build
GitHub Actions runs host unit tests and builds arm64-v8a with Android NDK r28c. The Android job uploads MSBBedrock.levipack on success. A successful CI build does not replace an on-device LeviLauncher/Minecraft test.

## Status
See docs/API_STATUS.md for implemented APIs and limitations, and docs/SERVER_BRIDGE.md for the server-side bridge security boundary. Physical-device testing is still needed for the exact Minecraft and LeviLauncher versions.
