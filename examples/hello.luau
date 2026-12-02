-- MSB Bedrock starter script
-- Scripts currently run once in their own isolated Luau VM.
-- print() is routed to Android logcat under the MSB-Bedrock tag.

print("Hello from MSB Bedrock!")
print("Luau runtime is alive.")

local function greet(name: string): string
    return "Hello, " .. name .. "!"
end

print(greet("LeviLauncher"))
