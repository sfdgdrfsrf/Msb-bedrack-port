# Roblox API compatibility status

This is a compatibility layer, not Roblox's proprietary engine. Scripts execute locally in Luau and can use the subset listed below.

## Implemented
- Roblox Luau compiler and VM for .lua and .luau.
- Separate legacy PUC Lua 5.1 runtime for .lua51 scripts, with filesystem/process/package/debug libraries removed and an instruction budget.
- Vector3 construction, arithmetic, magnitude, unit, dot, cross, and lerp.
- CFrame construction, Position, LookVector, and translation composition. This is not full Roblox rotation/matrix math.
- Color3.new and Color3.fromRGB.
- Instance.new, Name, ClassName, Parent, Children, IsA, FindFirstChild, GetChildren, Destroy.
- game:GetService for Workspace and Players.
- Optional BedrockTools ABI bridge for local-player tick snapshots (name, position, rotation).
- Mod-menu text editor configuration and an on-screen Run Luau button.

## Not yet implemented
- Full Roblox DataModel semantics, RunService, task scheduler, signals/events, physics, TweenService, UserInputService, animations, Humanoid movement, remotes, all entity enumeration, block modification, or server scripts.
- Full CFrame transform math, Vector2/UDim2/Enum and all other Roblox datatypes.
- Persistent script VMs and callbacks. Current scripts execute to completion in isolated VMs.
- A Bedrock dedicated-server adapter. BedrockTools' exposed ABI is a client API.

## Multiplayer security
The permission manager grants local script execution, local-player reads, and client visuals only. World mutation, server execution, and admin capabilities are denied. A trusted server-side companion and authenticated protocol are required before those permissions can be granted. Client-side checks do not secure a server.

## Runtime validation
GitHub Actions runs host-side Vector3 tests and builds the ARM64 native library and LeviPack. It cannot launch Minecraft or LeviLauncher on a remote runner. Run tests/roblox_api_smoke.luau in game and verify the MSB-Bedrock log. Physical-device validation is still required.
