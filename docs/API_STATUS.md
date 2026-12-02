# API and engine compatibility status

This is an independent Bedrock/LeviLauncher implementation, not a drop-in Roblox engine and not yet a complete JDR's MSB port.

## Implemented subset
- Luau VM/compiler and isolated script execution.
- Basic Vector3, CFrame, Color3, Instance, Workspace, Players, and game:GetService.
- Read-only snapshots for local player and loaded actors when BedrockTools is available.
- Local script/editor execution and logcat output.

## Missing Roblox compatibility
A meaningful compatibility target requires explicit versioning and conformance tests. Major missing areas include:

- Datatypes: Vector2, Vector2int16, Vector3int16, full matrix/quaternion CFrame, ColorSequence, NumberRange, NumberSequence, Ray, Rect, Region3, UDim, UDim2, BrickColor, Enum, Axes, Faces, PhysicalProperties, TweenInfo.
- Object model and services: complete Instance lifecycle, ancestry/events, attributes, tags, CollectionService, ReplicatedStorage, ServerStorage, StarterPlayer, Lighting, SoundService, RunService, UserInputService, ContextActionService, HttpService, DataStoreService, MarketplaceService and more.
- Events and scheduling: RBXScriptSignal/RBXScriptConnection, task.spawn/defer/delay/wait, Heartbeat/Stepped/RenderStepped, cancellation and persistent VM lifetime.
- Parts/physics: BasePart properties, assemblies, collision/query, raycasts, overlap queries, constraints, joints, humanoid states, character controllers, forces, replication and deterministic server simulation.
- Humanoids/characters: Humanoid, Animator, AnimationTrack, Players.Character lifecycle, movement, health, tools, accessories and rig support.
- Networking/security: RemoteEvent/RemoteFunction mapped to authenticated server requests, per-player ACLs and rate limits.
- Bedrock mapping: blocks, dimensions, entities, inventory, effects, commands, UI, world lifecycle, persistence and version-specific adapters.

## Local-world mutation foundation

`src/bedrock/LocalWorldAuthority.*` defines a fail-closed interface for local-world block updates, entity spawning, and local-player teleportation. It requires an explicit owned-world authorization flag and a version-matched `LocalWorldBackend`. The current BedrockTools adapter does not expose verified mutation calls, so no concrete backend is installed yet; these operations correctly report `BackendUnavailable` rather than pretending to change the game. This path does not require BDS once a supported in-process Bedrock API is available. It is local-only and does not grant authority over remote multiplayer worlds.

## Server execution
The separate `server/` module provides a transport-independent HMAC-SHA256 request verifier, timestamp freshness checks, nonce replay protection, payload caps, constant-time MAC comparison and a strict action allowlist. It is not a network daemon or Bedrock Dedicated Server plugin. The LeviLauncher client continues to deny remote server execution and world mutation until a trusted server adapter, secure pairing, transport and real server tests exist. See [SERVER_BRIDGE.md](SERVER_BRIDGE.md).

## Complete port status
A complete Roblox engine port is not a realistic single-mod patch: Roblox's engine, replication, physics, rendering, asset pipeline and service runtime are proprietary and differ fundamentally from Minecraft Bedrock. A complete JDR's MSB port also requires the original implementation's full source/API behavior and compatibility tests. This repository can pursue a broad compatibility layer, but must not label it complete until it passes a published conformance suite.
