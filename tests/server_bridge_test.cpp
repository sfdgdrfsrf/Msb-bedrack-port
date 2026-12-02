#include "ServerBridge.hpp"
#include <cassert>
#include <cstdint>
#include <string>
#include <vector>
using namespace msb::server;
struct FakeServer final : AuthoritativeAdapter {
    int calls = 0;
    bool apply(const std::string&, const std::string&) override { ++calls; return true; }
};
int main() {
    std::vector<std::uint8_t> secret(32, 0x5a);
    RequestVerifier verifier(secret);
    FakeServer server;
    Request r;
    r.unixSeconds = 1000;
    r.nonce = "fresh-nonce-1";
    r.action = "world.set_block";
    r.payload = "{x:1,y:64,z:1,block:'stone'}";
    r.macHex = RequestVerifier::signForClient(r, secret);
    assert(verifier.handle(r, 1000, server) == Result::Accepted);
    assert(server.calls == 1);
    assert(verifier.handle(r, 1000, server) == Result::Replay);
    Request denied = r;
    denied.nonce = "fresh-nonce-2";
    denied.action = "lua.eval";
    denied.macHex = RequestVerifier::signForClient(denied, secret);
    assert(verifier.handle(denied, 1000, server) == Result::ActionDenied);
    Request tampered = r;
    tampered.nonce = "fresh-nonce-3";
    tampered.payload += "!";
    assert(verifier.handle(tampered, 1000, server) == Result::BadMac);
    Request stale = r;
    stale.nonce = "fresh-nonce-4";
    stale.unixSeconds = 900;
    stale.macHex = RequestVerifier::signForClient(stale, secret);
    assert(verifier.handle(stale, 1000, server) == Result::BadTimestamp);
    return 0;
}
