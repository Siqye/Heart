local player = Scene.CreateEntity(10, 10, 20, 20)
player:SetPosition(12, 10)
local x, y = player:GetPosition()
print("Entity position:", x, y)