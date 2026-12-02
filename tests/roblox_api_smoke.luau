local v = Vector3.new(3, 4, 0)
assert(math.abs(v.Magnitude - 5) < 0.001, "Vector3.Magnitude")
assert((v + Vector3.new(1, 0, 0)).X == 4, "Vector3 addition")
assert(v:Dot(Vector3.new(0, 1, 0)) == 4, "Vector3:Dot")
local cf = CFrame.new(10, 20, 30)
assert(cf.Position.X == 10, "CFrame.Position")
local part = Instance.new("Part")
part.Name = "TestPart"
part.Parent = workspace
assert(workspace:FindFirstChild("TestPart") == part, "Instance parenting")
assert(part:IsA("BasePart"), "Instance:IsA")
part:Destroy()
print("MSB API smoke test passed")
