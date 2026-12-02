# Server bridge design and security

## What is implemented

The `server/` directory contains a transport-independent authoritative request verifier. A trusted server process can embed it and connect it to its own Bedrock Dedicated Server/plugin API through `AuthoritativeAdapter`.

The verifier enforces:
- HMAC-SHA256 authentication with a shared secret of at least 256 bits.
- Constant-time MAC comparison.
- A short timestamp window (30 seconds by default).
- Nonce replay rejection and bounded payload size.
- A narrow action allowlist; arbitrary Lua source/eval and shell commands are never accepted.
- A second, game-specific validation boundary in the server adapter.

## What is not implemented

This is not yet a running network daemon, Bedrock Dedicated Server plugin, or a client/server deployment. The project does not currently include a compatible Bedrock server hook/API, transport framing, pairing UI, key provisioning, TLS, or per-player authorization. Do not expose the verifier directly to the internet. The eventual transport must use TLS, bind identities to authenticated player sessions, rate-limit requests, and provision unique high-entropy secrets securely. The client must never ship with a shared production secret compiled into the APK.

The current LeviLauncher client still denies remote server execution and world mutation. Those permissions must remain denied until a trusted server adapter and authenticated deployment are installed and tested. The verifier is a foundation, not a claim that multiplayer execution is already working.

## Client/server flow

1. The user installs the server component on a server they administer.
2. The server provisions a unique secret to the authorized client using an out-of-band secure pairing flow.
3. The client signs a typed action request (timestamp, unique nonce, action, payload).
4. The server verifies authentication, freshness, replay protection, and action allowlisting.
5. The Bedrock-specific adapter independently validates the caller's role, target, coordinates, entity type, and game rules before applying a mutation.
6. The server returns a structured result; clients never decide whether a world mutation succeeded.

## Required next integrations

- A maintained Bedrock Dedicated Server extension API for the target server version.
- TLS transport and secure pairing/secret storage.
- Per-player ACLs and rate limits.
- Typed, schema-validated payloads for each action.
- Integration tests against a real dedicated server and two clients.
