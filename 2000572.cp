const MINE_MAX_POS = Location(170, 62, 182)
const MINE_MIN_POS = Location(182, 6, 170)

const LAYER_ORE = {
    "6":  { minMax: [1, 5], ores: [Item('minecraft:diamond_block'), Item('minecraft:emerald_block')] },
    "17": { minMax: [5, 8], ores: [Item("gold_ore"), Item("iron_ore")]},
    "32": { minMax: [8, 15], ores: [Item("coal_ore"), Item("copper_ore")] }
}

on PLAYER_CHAT {
    if (Event.chatMessageEquals("g")) {
        call generateMine(Item('minecraft:barrier'))
    } else {
        call generateMine(Item('minecraft:air'))
    }
}

on PLAYER_JOIN {
    Player.giveItems(Item('minecraft:acacia_fence'))
}

on PLAYER_RIGHT_CLICK {
    if (Player.holding(Item('minecraft:acacia_fence'))) {
        Player.openLinkBook("https://github.com/NeilAvgust/MLCT-Plus/tree/main")
    }
}

function generateMine(inputBlock: item) {
    if (init != 1) {
        init =  1
        baseY = MINE_MIN_POS.y
        height = MINE_MAX_POS.y - baseY + 1
        filled = 1
        Blocks.fill(block: inputBlock, pos1: MINE_MIN_POS, pos2: MINE_MAX_POS.withCoordinates(y: baseY))
        basePercent = inputBlock == Item("air") ? 100 : 50
    }
    if (filled < height) {
        amount = filled.min(height - filled).min(10)
        Blocks.copy(pos1: MINE_MIN_POS, pos2: MINE_MAX_POS.withCoordinates(y: baseY + amount - 1), from: MINE_MIN_POS, paste: MINE_MIN_POS.withCoordinates(y: baseY + filled))
        filled += amount
        Player.actionBar("§eГенерация шахты §f${floor(basePercent * filled / height)}%") @ALL
        wait(10)
        call generateMine
    } else {
        init = -1
        if (inputBlock != Item('minecraft:air')) {
            call generateOre
        }
    }
}

function generateOre() {
    if init != 1 {
        init = 1
        oreY = MINE_MIN_POS.y
        oreCount = 0
        layers = LAYER_ORE
    }
    if oreY <= MINE_MAX_POS.y {
        if oreCount == 0 {
            if layers.hasKey("${oreY}") {
                { minMax, ores } = layers["${oreY}"]
                [ lo, hi ] = minMax
            }
            oreCount = random(lo, hi + 1)
        }
        orePos = Location(random(MINE_MAX_POS.x, MINE_MIN_POS.x + 1), oreY, random(MINE_MIN_POS.z, MINE_MAX_POS.z + 1))
        Blocks.set(at: orePos, preferredBlock: ores.random())
        oreCount--
        if oreCount == 0 {
            oreY++
            Player.actionBar("§eГенерация шахты §f${50 + floor(50 * (oreY - generateMine.baseY) / generateMine.height)}%") @ALL
        }
        wait(min(1, max(0, Value.PLOT_ACTION_COUNTER - (Value.PLOT_ONLINE * 400 + 300))))
        call generateOre next_tick
    } else {
        init = -1
    }
}
