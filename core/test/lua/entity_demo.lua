local player = Scene.CreateEntity(10, 10, 20, 20, "test/textures/test1.png")
player:SetPosition(12, 10) -- Player
local x, y = player:GetPosition()
-- print("Entity position:", x, y)