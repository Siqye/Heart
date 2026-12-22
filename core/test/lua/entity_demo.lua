local player = Scene.CreateEntity(10, 10, 2, 2, "test/textures/test2.png")
player:SetPosition(1, 1) -- Player
player:SetMaxSpeed(5)
player:SetSpeed(2,2)
local x, y = player:GetPosition()
-- print("Entity position:", x, y)