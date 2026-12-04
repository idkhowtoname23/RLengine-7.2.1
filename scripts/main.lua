-- =========================================================================
-- CYBER RUNNER 3D - High-Performance 3D Arcade Runner for RLengine 7.2.1
-- =========================================================================

RL.Log("==================================================")
RL.Log("  CYBER RUNNER 3D (7.2.1) - Initializing...       ")
RL.Log("==================================================")

local STATE_MENU = 0
local STATE_PLAYING = 1
local STATE_GAMEOVER = 2

local gameState = STATE_MENU

local LANES = { -2.8, 0.0, 2.8 }
local currentLane = 2

local player = {
    entity = nil,
    thruster = nil,
    light = nil,
    x = 0.0,
    y = 0.5,
    z = 0.0,
    targetX = 0.0,
    vy = 0.0,
    isGrounded = true,
    lives = 3,
    invincibleTimer = 0.0,
    roll = 0.0
}

local camBaseY = 4.2
local camBaseZ = -7.5
local camPitch = 18.0
local screenShake = 0.0

local score = 0
local highScore = 0
local distance = 0.0
local speed = 20.0
local baseSpeed = 20.0
local maxSpeed = 45.0
local gameTimer = 0.0

local subEnginesInitialized = false
local dayNightEnabled = false

local roadSegments = {}
local laneStripes = {}
local sideRails = {}
local sceneryTowers = {}
local obstacles = {}
local collectibles = {}

local obstacleSpawnTimer = 0.0
local collectibleSpawnTimer = 0.5

local function Clamp(val, minVal, maxVal)
    if val < minVal then return minVal end
    if val > maxVal then return maxVal end
    return val
end

local function Lerp(a, b, t)
    return a + (b - a) * t
end

function Init()
    RL.Log("[CyberRunner] Spawning 3D World and Track on RLengine 7.2.1...")

    RL.Camera.SetPerspective(65.0, 0.1, 1000.0)
    RL.Camera.SetPosition(0.0, camBaseY, camBaseZ)
    RL.Camera.SetRotation(camPitch, 0.0, 0.0)
    RL.Camera.SetZoom(1.0)

    -- Directional Sun Light (4-Cascade Shadow Mapping + PBR)
    local sunLight = RL.Scene.CreateEntity("SunLight")
    sunLight:SetPosition(10.0, 25.0, -10.0)
    sunLight:SetRotation(0.84, -0.44, 0.0)
    sunLight:SetLight("Directional", 0.95, 0.97, 1.0, 2.2, 500.0)

    -- Road Segments
    for i = 1, 4 do
        local road = RL.Scene.CreateEntity("RoadSegment_" .. i)
        road:SetMesh("Cube")
        road:SetScale(8.0, 0.2, 30.0)
        road:SetPosition(0.0, -0.1, (i - 1) * 30.0)
        road:SetColor(0.05, 0.07, 0.12, 1.0)
        road:SetMaterial(0.35, 0.35, 1.0)
        table.insert(roadSegments, road)
    end

    -- Neon Guardrails
    for i = 1, 4 do
        local zPos = (i - 1) * 30.0

        local railL = RL.Scene.CreateEntity("RailL_" .. i)
        railL:SetMesh("Cube")
        railL:SetScale(0.3, 0.6, 30.0)
        railL:SetPosition(-4.2, 0.2, zPos)
        railL:SetColor(0.0, 0.9, 1.0, 1.0)
        railL:SetMaterial(0.2, 0.25, 1.0)
        table.insert(sideRails, railL)

        local railR = RL.Scene.CreateEntity("RailR_" .. i)
        railR:SetMesh("Cube")
        railR:SetScale(0.3, 0.6, 30.0)
        railR:SetPosition(4.2, 0.2, zPos)
        railR:SetColor(1.0, 0.12, 0.65, 1.0)
        railR:SetMaterial(0.2, 0.25, 1.0)
        table.insert(sideRails, railR)
    end

    -- Lane Stripes
    for i = 1, 16 do
        local stripeL = RL.Scene.CreateEntity("StripeL_" .. i)
        stripeL:SetMesh("Cube")
        stripeL:SetScale(0.12, 0.05, 2.5)
        stripeL:SetPosition(-1.4, 0.02, (i - 1) * 6.0)
        stripeL:SetColor(0.25, 0.7, 1.0, 0.9)
        stripeL:SetMaterial(0.1, 0.2, 1.0)

        local stripeR = RL.Scene.CreateEntity("StripeR_" .. i)
        stripeR:SetMesh("Cube")
        stripeR:SetScale(0.12, 0.05, 2.5)
        stripeR:SetPosition(1.4, 0.02, (i - 1) * 6.0)
        stripeR:SetColor(0.25, 0.7, 1.0, 0.9)
        stripeR:SetMaterial(0.1, 0.2, 1.0)

        table.insert(laneStripes, { left = stripeL, right = stripeR, z = (i - 1) * 6.0 })
    end

    -- Cyberpunk Skyline Towers
    for i = 1, 8 do
        local towerL = RL.Scene.CreateEntity("TowerL_" .. i)
        towerL:SetMesh("Cube")
        towerL:SetScale(2.5, 12.0 + (i % 3) * 4.0, 2.5)
        towerL:SetPosition(-9.0 - (i % 2) * 2.0, 6.0, i * 15.0)
        towerL:SetColor(0.08, 0.12, 0.24, 1.0)
        towerL:SetMaterial(0.6, 0.4, 1.0)

        local towerR = RL.Scene.CreateEntity("TowerR_" .. i)
        towerR:SetMesh("Cube")
        towerR:SetScale(2.5, 10.0 + ((i + 1) % 3) * 4.0, 2.5)
        towerR:SetPosition(9.0 + (i % 2) * 2.0, 5.0, i * 15.0)
        towerR:SetColor(0.14, 0.08, 0.24, 1.0)
        towerR:SetMaterial(0.6, 0.4, 1.0)

        table.insert(sceneryTowers, { entL = towerL, entR = towerR, z = i * 15.0 })
    end

    -- Player Ship + Thruster + Dynamic Point Light
    player.entity = RL.Scene.CreateEntity("PlayerShip")
    player.entity:SetMesh("Cube")
    player.entity:SetScale(0.9, 0.7, 1.6)
    player.entity:SetPosition(0.0, 0.5, 0.0)
    player.entity:SetColor(0.0, 0.95, 1.0, 1.0)
    player.entity:SetMaterial(0.85, 0.2, 1.0)

    player.thruster = RL.Scene.CreateEntity("PlayerThruster")
    player.thruster:SetMesh("Cube")
    player.thruster:SetScale(0.4, 0.4, 0.4)
    player.thruster:SetPosition(0.0, 0.5, -0.9)
    player.thruster:SetColor(1.0, 0.6, 0.0, 1.0)
    player.thruster:SetMaterial(0.1, 0.2, 1.0)

    player.light = RL.Scene.CreateEntity("PlayerGlow")
    player.light:SetPosition(0.0, 1.4, 0.8)
    player.light:SetLight("Point", 0.1, 0.9, 1.0, 4.5, 16.0)

    RL.UI.SetHUD(score, distance, player.lives, speed, gameState, highScore)
    RL.Log("[CyberRunner] 3D Scene initialized on RLengine 7.2.1!")
end

local function ResetGame()
    currentLane = 2
    player.x = LANES[currentLane]
    player.targetX = player.x
    player.y = 0.5
    player.vy = 0.0
    player.isGrounded = true
    player.lives = 3
    player.invincibleTimer = 0.0
    player.roll = 0.0

    score = 0
    distance = 0.0
    speed = baseSpeed
    gameTimer = 0.0
    screenShake = 0.0

    for _, obs in ipairs(obstacles) do
        if obs.entity and obs.entity:IsValid() then RL.Scene.DestroyEntity(obs.entity) end
    end
    obstacles = {}

    for _, col in ipairs(collectibles) do
        if col.entity and col.entity:IsValid() then RL.Scene.DestroyEntity(col.entity) end
    end
    collectibles = {}

    obstacleSpawnTimer = 1.0
    collectibleSpawnTimer = 0.5
    gameState = STATE_PLAYING
    RL.Log("[CyberRunner] Game Started!")
end

local function SpawnObstacle()
    local laneIdx = math.random(1, 3)
    local laneX = LANES[laneIdx]
    local spawnZ = 75.0
    local isTall = (math.random(1, 10) > 6)

    local ent = RL.Scene.CreateEntity("Obstacle_" .. math.random(1000, 9999))
    ent:SetMesh("Cube")

    local obsData = {
        entity = ent,
        x = laneX,
        y = isTall and 1.4 or 0.45,
        z = spawnZ,
        sx = 1.9,
        sy = isTall and 2.6 or 0.8,
        sz = 0.8,
        isTall = isTall
    }

    ent:SetScale(obsData.sx, obsData.sy, obsData.sz)
    ent:SetPosition(obsData.x, obsData.y, obsData.z)

    if isTall then
        ent:SetColor(1.0, 0.25, 0.0, 1.0)
    else
        ent:SetColor(0.95, 0.1, 0.2, 1.0)
    end
    ent:SetMaterial(0.4, 0.3, 1.0)

    table.insert(obstacles, obsData)
end

local function SpawnCollectible()
    local laneIdx = math.random(1, 3)
    local laneX = LANES[laneIdx]
    local spawnZ = 75.0 + math.random(3, 10)

    local ent = RL.Scene.CreateEntity("Gem_" .. math.random(1000, 9999))
    ent:SetMesh("Sphere")
    ent:SetScale(0.7, 0.7, 0.7)
    ent:SetPosition(laneX, 1.1, spawnZ)
    ent:SetColor(1.0, 0.88, 0.15, 1.0)
    ent:SetMaterial(0.95, 0.15, 1.0)

    table.insert(collectibles, {
        entity = ent,
        x = laneX,
        y = 1.1,
        z = spawnZ,
        rotY = 0.0,
        floatSeed = math.random() * 6.28
    })
end

function Update(dt)
    dt = Clamp(dt, 0.001, 0.05)

    if not subEnginesInitialized and RL.SubEngines then
        subEnginesInitialized = true
        RL.SubEngines.SetEnabled("DayNightCycle", true)
        dayNightEnabled = RL.SubEngines.IsEnabled("DayNightCycle")
        RL.Log("[SubEngines] DayNightCycle enabled = " .. tostring(dayNightEnabled))
    end

    if RL.SubEngines and RL.Input.IsKeyPressed("T") then
        dayNightEnabled = not RL.SubEngines.IsEnabled("DayNightCycle")
        RL.SubEngines.SetEnabled("DayNightCycle", dayNightEnabled)
        RL.Log("[SubEngines] DayNightCycle = " .. tostring(dayNightEnabled))
    end

    if gameState == STATE_MENU then
        if RL.Input.IsKeyPressed("SPACE") or RL.Input.IsKeyPressed("ENTER") then
            ResetGame()
        end
        RL.UI.SetHUD(score, distance, player.lives, speed, gameState, highScore)
        return
    end

    if gameState == STATE_GAMEOVER then
        if RL.Input.IsKeyPressed("R") or RL.Input.IsKeyPressed("SPACE") then
            ResetGame()
        end
        RL.UI.SetHUD(score, distance, player.lives, speed, gameState, highScore)
        return
    end

    gameTimer = gameTimer + dt
    distance = distance + speed * dt
    score = score + math.floor(speed * dt * 2.0)
    if score > highScore then highScore = score end
    speed = Clamp(baseSpeed + (distance / 60.0) * 1.5, baseSpeed, maxSpeed)

    if player.invincibleTimer > 0.0 then
        player.invincibleTimer = player.invincibleTimer - dt
        local flash = (math.sin(gameTimer * 30.0) > 0)
        player.entity:SetVisible(flash)
        player.thruster:SetVisible(flash)
    else
        player.entity:SetVisible(true)
        player.thruster:SetVisible(true)
    end

    if RL.Input.IsKeyPressed("A") or RL.Input.IsKeyPressed("LEFT") then
        if currentLane > 1 then currentLane = currentLane - 1 end
    end
    if RL.Input.IsKeyPressed("D") or RL.Input.IsKeyPressed("RIGHT") then
        if currentLane < 3 then currentLane = currentLane + 1 end
    end
    player.targetX = LANES[currentLane]

    if player.isGrounded and (RL.Input.IsKeyPressed("SPACE") or RL.Input.IsKeyPressed("W") or RL.Input.IsKeyPressed("UP")) then
        player.vy = 12.5
        player.isGrounded = false
    end

    if not player.isGrounded then
        player.vy = player.vy - 34.0 * dt
        player.y = player.y + player.vy * dt
        if player.y <= 0.5 then
            player.y = 0.5
            player.vy = 0.0
            player.isGrounded = true
        end
    end

    local deltaX = (player.targetX - player.x)
    player.x = player.x + deltaX * (16.0 * dt)
    player.roll = Lerp(player.roll, -deltaX * 0.15, 12.0 * dt)

    player.entity:SetPosition(player.x, player.y, player.z)
    player.entity:SetRotation(0.0, 0.0, player.roll)

    local thrusterScale = 0.35 + 0.1 * math.sin(gameTimer * 40.0)
    player.thruster:SetScale(thrusterScale, thrusterScale, 0.45)
    player.thruster:SetPosition(player.x, player.y, player.z - 0.9)
    player.light:SetPosition(player.x, player.y + 0.9, player.z + 0.8)

    for _, road in ipairs(roadSegments) do
        local rx, ry, rz = road:GetPosition()
        rz = rz - speed * dt
        if rz < -30.0 then rz = rz + 120.0 end
        road:SetPosition(rx, ry, rz)
    end

    for _, rail in ipairs(sideRails) do
        local rx, ry, rz = rail:GetPosition()
        rz = rz - speed * dt
        if rz < -30.0 then rz = rz + 120.0 end
        rail:SetPosition(rx, ry, rz)
    end

    for _, pair in ipairs(laneStripes) do
        pair.z = pair.z - speed * dt
        if pair.z < -10.0 then pair.z = pair.z + 96.0 end
        pair.left:SetPosition(-1.4, 0.02, pair.z)
        pair.right:SetPosition(1.4, 0.02, pair.z)
    end

    for _, pair in ipairs(sceneryTowers) do
        pair.z = pair.z - (speed * 0.7) * dt
        if pair.z < -20.0 then pair.z = pair.z + 120.0 end
        local lx, ly, _ = pair.entL:GetPosition()
        local rx, ry, _ = pair.entR:GetPosition()
        pair.entL:SetPosition(lx, ly, pair.z)
        pair.entR:SetPosition(rx, ry, pair.z)
    end

    local spawnInterval = Clamp(1.6 - (speed - baseSpeed) * 0.03, 0.85, 1.6)
    obstacleSpawnTimer = obstacleSpawnTimer + dt
    if obstacleSpawnTimer >= spawnInterval then
        obstacleSpawnTimer = 0.0
        SpawnObstacle()
    end

    collectibleSpawnTimer = collectibleSpawnTimer + dt
    if collectibleSpawnTimer >= 1.2 then
        collectibleSpawnTimer = 0.0
        SpawnCollectible()
    end

    local remainingObstacles = {}
    for _, obs in ipairs(obstacles) do
        obs.z = obs.z - speed * dt
        obs.entity:SetPosition(obs.x, obs.y, obs.z)

        if player.invincibleTimer <= 0.0 then
            local dx = math.abs(player.x - obs.x)
            local dz = math.abs(player.z - obs.z)
            local dy = math.abs(player.y - obs.y)

            if dx < 1.1 and dz < 0.9 and dy < (obs.sy * 0.5 + 0.35) then
                player.lives = player.lives - 1
                player.invincibleTimer = 1.3
                screenShake = 0.4
                RL.Log("[CyberRunner] Barrier collision! Lives remaining: " .. player.lives)

                if player.lives <= 0 then
                    gameState = STATE_GAMEOVER
                    RL.Log("[CyberRunner] GAME OVER! Final Score: " .. score)
                end
            end
        end

        if obs.z < -10.0 then
            RL.Scene.DestroyEntity(obs.entity)
        else
            table.insert(remainingObstacles, obs)
        end
    end
    obstacles = remainingObstacles

    local remainingCollectibles = {}
    for _, col in ipairs(collectibles) do
        col.z = col.z - speed * dt
        col.rotY = col.rotY + 4.0 * dt
        col.y = 1.0 + 0.25 * math.sin(gameTimer * 5.0 + col.floatSeed)

        col.entity:SetPosition(col.x, col.y, col.z)
        col.entity:SetRotation(0.0, col.rotY, 0.0)

        local distSq = (player.x - col.x)^2 + (player.y - col.y)^2 + (player.z - col.z)^2
        if distSq < 1.4 then
            score = score + 100
            RL.Scene.DestroyEntity(col.entity)
        elseif col.z < -10.0 then
            RL.Scene.DestroyEntity(col.entity)
        else
            table.insert(remainingCollectibles, col)
        end
    end
    collectibles = remainingCollectibles

    if screenShake > 0.0 then
        screenShake = math.max(0.0, screenShake - dt * 1.8)
    end
    local shakeX = (math.random() - 0.5) * 2.0 * screenShake * 0.6
    local shakeY = (math.random() - 0.5) * 2.0 * screenShake * 0.6

    local camX = Lerp(0.0, player.x * 0.35, 0.8) + shakeX
    local camY = camBaseY + (player.y - 0.5) * 0.25 + shakeY
    RL.Camera.SetPosition(camX, camY, camBaseZ)
    RL.Camera.SetRotation(camPitch, 0.0, player.roll * 0.25)

    RL.UI.SetHUD(score, distance, player.lives, speed, gameState, highScore)
end
