# Гонка прыжков

Кто первым прыгнет три раза после сигнала, тот и выиграл. На попытку даём 15 секунд. Начать можно одному. Поздно зашедшие игроки посмотрят раунд и смогут участвовать в следующем.

[1. Первый прыжок](../README.md#первый-прыжок) · [2. Личный счёт](jumps.md) · [3. Старт](#общий-старт) · [4. Время](#часы) · [5. Победа](#победитель) · [6. Выход](#если-игрок-ушёл) · [7. Реванш](#реванш) · [8. План](project.md#план-гонки)

Каждый шаг ниже содержит весь `main.cp`. Замени предыдущую версию целиком. Если дописать новую в конец, в игре окажутся повторные объявления и обработчики. Сначала внеси правку сам, затем раскрой полный файл и сравни. После каждого шага выполни проверку и сборку. Для игры [перенеси свежий JSON на тестовый плот](plot.md). Импорт заменяет прежний код.

## Общий старт

В прошлом уроке один игрок мог финишировать, пока второй ещё заходил. Теперь прыжки начнут считаться только после сообщения `#старт` в чате.

Добавь состояние гонки `phase`. Перечисление `Phase` даёт числам имена. Пока игра ждёт, в `phase` лежит `Phase.READY`. При входе `??=` запишет это значение, только если записи ещё нет. Обычное `=` позволило бы опоздавшему вернуть всю игру к началу.

В `PLAYER_CHAT` проверь всё сообщение через `Event.chatMessageEquals`. Отмени через `Event.cancel()` только команду. Тогда обычный разговор останется в чате. Если старт разрешён, вызови `beginRace`. Функция объединяет несколько действий под одним именем. В строке `call beginRace()` они выполняются по порядку.

Внутри `Select.allPlayers()` участники получают `racing = 1` и нулевой счёт. Теперь в адресе стоит `Current.uuid`. При сбросе `Current` по очереди обозначает каждого игрока. С прежним `Event.player.uuid` игра сбрасывала бы один и тот же счёт автора сообщения.

<details>
<summary>Полный main.cp для этого шага</summary>

```cp
const GOAL = 3
enum Phase { READY = 1, RUNNING, OVER }

global phase: Phase
global racing: number @per(Current.uuid)
global jumps: number @per(Current.uuid)

on PLAYER_JOIN {
    phase ??= Phase.READY
    racing = 0
    if phase == Phase.READY {
        Player.message("Напиши #старт, чтобы начать гонку.")
    } else {
        Player.message("Ты зритель.")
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
    phase = Phase.RUNNING
    Select.allPlayers() {
        racing = 1
        jumps = 0
    }
    Player.message("Старт! Цель — ", GOAL) @ALL
}

on PLAYER_JUMP {
    if phase == Phase.RUNNING && racing == 1 && jumps < GOAL {
        jumps++
        if jumps == GOAL {
            Player.message("Финиш! ", jumps, "/", GOAL)
        } else {
            Player.message("Прыжки ", jumps, "/", GOAL)
        }
    }
}
```

</details>

**Проверь.** Прыгни до команды. Счёт должен молчать. Отправь обычное сообщение, затем `#старт`. Прыгни, ещё раз напиши `#старт` и прыгни снова. Должно получиться `2/3`. Пока каждый заканчивает сам, повторного старта нет.

## Часы

Дадим всем три секунды на подготовку. В функции старта поставь фазу `COUNTDOWN`, запиши `seconds = COUNTDOWN` и запусти `start clock`. Первая тройка появляется сразу. Таймер `loop clock every 20 ticks` получит первый ход через 20 игровых тиков. При обычной скорости это секунда.

Каждый проход начинается со всех играющих. Если втроём выполнить `seconds--`, счётчик уменьшится сразу на три. Поставь перед ним `Select.randomPlayer()`. Теперь число меняет один игрок, при этом сообщения с `@ALL` видят все. Выбранный игрок не получает преимущества.

<details>
<summary>Полный main.cp для этого шага</summary>

```cp
const GOAL = 3
const COUNTDOWN = 3
const DURATION = 15
enum Phase { READY = 1, COUNTDOWN, RUNNING, OVER }

global phase: Phase
global seconds: number
global racing: number @per(Current.uuid)
global jumps: number @per(Current.uuid)

on PLAYER_JOIN {
    phase ??= Phase.READY
    racing = 0
    if phase == Phase.READY {
        Player.message("Напиши #старт, чтобы начать гонку.")
    } else {
        Player.message("Ты зритель.")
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
    Select.allPlayers() {
        racing = 1
        jumps = 0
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
        stop clock
        phase = Phase.OVER
    } else {
        Player.actionBar("Осталось ${seconds} с") @ALL
    }
}

on PLAYER_JUMP {
    if phase == Phase.RUNNING && racing == 1 && jumps < GOAL {
        jumps++
        if jumps == GOAL {
            Player.message("Финиш! ", jumps, "/", GOAL)
        } else {
            Player.message("Прыжки ", jumps, "/", GOAL)
        }
    }
}
```

</details>

**Проверь вдвоём.** В чате должны пройти 3, 2, 1 и старт. Прыжки во время подготовки ничего не дают. После старта оставайся на месте. Над панелью предметов пойдёт отсчёт, затем придёт «Время вышло!». Таймер остановится. Пока даже после личного финиша приходится ждать конца времени.

## Победитель

Внутри проверки `jumps == GOAL` запомни имя прыгнувшего. Если передать в сообщение для всех непосредственно `Current.name`, получатели могут увидеть собственные имена. Здесь запись `winner = Current.name` происходит до рассылки, пока цель одна.

Победа и истечение времени заканчивают одну игру. Вынеси остановку часов и смену фазы в `finish`. При следующем прыжке условие `phase == Phase.RUNNING` уже ложно.

<details>
<summary>Полный main.cp для этого шага</summary>

```cp
const GOAL = 3
const COUNTDOWN = 3
const DURATION = 15
enum Phase { READY = 1, COUNTDOWN, RUNNING, OVER }

global phase: Phase
global seconds: number
global winner: text
global racing: number @per(Current.uuid)
global jumps: number @per(Current.uuid)

on PLAYER_JOIN {
    phase ??= Phase.READY
    racing = 0
    if phase == Phase.READY {
        Player.message("Напиши #старт, чтобы начать гонку.")
    } else {
        Player.message("Ты зритель.")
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
    Select.allPlayers() {
        racing = 1
        jumps = 0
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

function finish {
    stop clock
    phase = Phase.OVER
}
```

</details>

**Проверь.** Дойдите вдвоём до `2/3` и по очереди прыгните ещё раз. Оба должны увидеть одно и то же имя. Побеждает тот, чей решающий прыжок игра обработала первым. После победы подожди 15 секунд. Сообщение об истечении времени появиться не должно.

## Если игрок ушёл

Пусть двое начали гонку, третий пришёл позже и остался зрителем. Если участники выйдут, зачем зрителю ждать конца отсчёта?

Посчитай участников в `beginRace`. До выборки один раз запиши `runners = 0`. Внутри выборки прибавь единицу за каждого. Это тот же эффект, от которого мы защищали часы.

В `PLAYER_QUIT` проверь и личный флаг, и фазу. Сразу убери флаг и вычти одного участника. Уход зрителя не должен изменить счёт. Не откладывай эту проверку через `wait`. После выхода игрок может стать недоступен.

<details>
<summary>Полный main.cp для этого шага</summary>

```cp
const GOAL = 3
const COUNTDOWN = 3
const DURATION = 15
enum Phase { READY = 1, COUNTDOWN, RUNNING, OVER }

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
        Player.message("Ты зритель.")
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
    phase = Phase.OVER
}
```

</details>

**Проверь.** Один участник выходит и возвращается. Теперь он зритель, его прыжки не засчитываются. Если выйдет и второй участник, оставшийся зритель увидит «Все участники вышли». В этой версии игра ещё останется в `OVER`.

## Реванш

Верни `phase` в `READY` при любом завершении. Удали ненужный `OVER` из перечисления. В `finish` обнули число участников и сбрось личный флаг для всех. Сами очки можно оставить до нового старта. В `beginRace` мы уже сбрасываем их перед первой попыткой.

<details>
<summary>Полный main.cp для этого шага</summary>

```cp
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
```

</details>

[Готовый файл example.cp](../example.cp) содержит эту же игру. Его можно открыть отдельно в VS Code. Для изменений сделай копию в своей папке.

**Что происходит с часами.** `stop clock` прекращает будущие проходы. При следующем `start clock` сервер продолжает оставшуюся часть интервала. Мы заново задаём число шагов, но от надписи «3» до первого уменьшения на повторном старте может пройти меньше 20 тиков. [Правила таймеров](../resources/LLM.txt#L275).

### Проверка целой игры

| Ситуация | Что должно произойти |
| --- | --- |
| На плоту никого | Команду старта некому отправить. При первом входе в пустой игровой мир код перезапускается. |
| Ты один | Напиши `#старт`, выиграй и начни ещё раз. Первое очко снова даст `1/3`. |
| Два игрока пишут `#старт` | Первый запуск меняет фазу сразу. Вторая команда не обнуляет часы. |
| Вход после команды, даже до сигнала | Новичок наблюдает. Следующая команда после завершения включит его в гонку. |
| Выход во время отсчёта | Если ещё есть участники, гонка продолжается. При выходе последнего участника раунд заканчивается. |
| Игрок уже играет и пишет `/play` | Проходят выход и вход. Если остальные продолжают, вернувшийся становится зрителем. |
| Никто не дошёл до цели | Через 15 шагов игрового таймера объявляется конец времени. Можно начинать снова. |
| Перезапуск кода | Временные значения и таймер исчезают. При входе `phase ??= Phase.READY` снова разрешает старт. |

Попробуй увеличить `GOAL` до 10. Успеваешь за 15 секунд? Измени только `DURATION` и сравни. Для обеих настроек используй положительные целые числа. Часы вычитают единицу **до** проверки на ноль.

**Дальше** · [Найди в плане самую широкую строку и дорогую ветку](project.md#план-гонки).
