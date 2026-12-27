const GOAL = 3
const COUNTDOWN = 3
const DURATION = 15
enum Phase { READY = 1, COUNTDOWN, RUNNING }

global phase: Phase
global seconds: number
global runners: number
global winner: text
global racing: number @per(Current.uuid)
global jumps: number @per(Current.uuid)

on PLAYER_JOIN {
    phase ??= Phase.READY
    racing = 0
    if phase == Phase.READY {
        Player.message("Напиши #старт, чтобы начать гонку.")
    } else {
        Player.message("Ты зритель. Дождись следующего старта.")
    }
}

on PLAYER_CHAT {
    if Event.chatMessageEquals("#старт") {
        Event.cancel()
        if phase == Phase.READY {
            call beginRace()
        } else {
            Player.message("Старт уже был.")
        }
    }
}

function beginRace {
    phase = Phase.COUNTDOWN
    runners = 0
    Select.allPlayers() {
        racing = 1
        jumps = 0
        runners++
    }
    seconds = COUNTDOWN
    Player.message("До старта ", seconds) @ALL
    start clock
}

loop clock every 20 ticks {
    Select.randomPlayer()
    seconds--
    if phase == Phase.COUNTDOWN {
        if seconds == 0 {
            phase = Phase.RUNNING
            seconds = DURATION
            Player.message("Старт! Цель — ", GOAL) @ALL
        } else {
            Player.message("До старта ", seconds) @ALL
        }
    } else if seconds == 0 {
        Player.message("Время вышло!") @ALL
        call finish()
    } else {
        Player.actionBar("Осталось ${seconds} с") @ALL
    }
}

on PLAYER_JUMP {
    if phase == Phase.RUNNING && racing == 1 && jumps < GOAL {
        jumps++
        if jumps == GOAL {
            winner = Current.name
            Player.message("Победил игрок ", winner) @ALL
            call finish()
        } else {
            Player.message("Прыжки ", jumps, "/", GOAL)
        }
    }
}

on PLAYER_QUIT {
    if racing == 1 && phase in [Phase.COUNTDOWN, Phase.RUNNING] {
        racing = 0
        runners--
        if runners == 0 {
            Player.message("Все участники вышли.") @ALL
            call finish()
        }
    }
}

function finish {
    stop clock
    phase = Phase.READY
    runners = 0
    racing = 0 @ALL
    Player.message("Новая гонка — #старт") @ALL
}
