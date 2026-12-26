# Creative+ · как писать игры на MineLand

Пиши код на DSL Creative+ в UTF-8. По умолчанию дай одну законченную программу .cp в одном блоке кода. Если пользователь меняет готовую игру, сохраняй её модули, имена, адреса и реестр событий. Уточни только существенные неизвестные данные плота. Отдели допущения от кода. Не утверждай, что проверял на сервере, если этого не делал.

**Как пользоваться файлом.** Сначала определи события и владельца каждой переменной. Для каждого действия найди точное имя и сигнатуру ниже. Проверь параметры, цель и куда записывается результат. Используй только синтаксис языка и публичные формы из этого файла. Если прямой операции нет, составь решение из известных действий или назови ограничение. Не придумывай методы по аналогии с другими языками.

## 1. Каркас

- Регистр важен. API и конструкторы пишутся с прописной, методы и поля в camelCase. Имена без кавычек лучше писать латиницей, начиная с буквы. Одна команда на строку или несколько через `;`. Внутри скобок допустимы переносы. Комментарии `//` и `/* … */`.
- Верхний уровень: `import`, `const`, `enum`, `global`, `on`, `function`, `inline function`, `loop`. Нужен хотя бы один исполняемый обработчик. Все действия и начальные записи переменных — внутри обработчиков.
- Тело в `{ }`. Нет классов, `let`, `return`, `break`, `continue`, `while`, обычного цикла `for` или объекта игрока с произвольными свойствами. Условия не присваиваются. Для флагов игры удобны 0 и 1.
- Примеры в блоках cp самостоятельны. Не объединяй их обработчики автоматически.

### Синтаксис программы

Ниже угловые скобки обозначают части правила. Квадратные скобки без кавычек означают необязательную часть, фигурные без кавычек означают повтор. Знаки в кавычках пишутся в программе. Полный список имён типов, полей, действий, переключателей и единиц приведён дальше.

```text
<программа> = { <импорт> } { <объявление> }
<импорт> = "import" "{" [ <имя> ["as" <имя>] { "," <имя> ["as" <имя>] } ] "}" "from" <строка>
<объявление> = "on" <событие> [ "(" "channel" ":" <строка> ")" ] [ "at" <позиция> ] <блок>
             | ["export"] ( <данные> | <функция> | <таймер> )
<данные> = "const" <имя> "=" <статическое выражение>
         | "enum" <имя> "{" <элементы> "}"
         | "global" ["saved"] <имя> [":" <тип>] [<адрес>]
<функция> = "function" <имя> [<параметры>] ["at" <позиция>] <блок>
          | "inline" "function" <имя> <параметры> ( <блок> | "=>" <выражение> )
<параметры> = "(" [ <параметр> { "," <параметр> } ] ")"
<параметр> = ["saved"] <имя> ":" <тип> [<адрес>] ["=" <статическое выражение>]
<таймер> = "loop" <имя> "every" <период> <единица> ["at" <позиция>] <блок>
<адрес> = "@" ( <строка> | "per" [ "(" <источник> ")" ] )
<тип> = <вариант> { "|" <вариант> }
<вариант> = <имя типа> [ "<" <тип> ">" ]
<блок> = "{" { <инструкция> } "}"
<инструкция> = "if" <условие> [<цель>] <блок> { "else" "if" <условие> [<цель>] <блок> } ["else" <блок>]
             | "call" <имя> [<аргументы>] ["next_tick"]
             | ("start" | "stop") <имя> { "," <имя> }
             | "wait" <число или выражение> [<единица>]
             | ( ["saved"] "var" | "global" ["saved"] ) <имя> [":" <тип>] ["=" <выражение>] [<адрес>] [<цель>]
             | <вызов> [<цель>] | [<место> "="] <селектор> <блок>
             | <место> <оператор записи> <выражение> [<цель>] | <шаг счётчика>
             | ["var"] <образец> "=" <выражение> [<цель>]
             | <места через запятую> "=" <значения через запятую>
<образец> = "[" <позиции> ["," "..." <место>] "]" | "{" <поля результата> "}"
<позиция образца> = <место> | "_" | <образец>
<поле результата> = <ключ> [":" <позиция образца>]
<аргументы> = "(" [ <аргумент> { "," <аргумент> } ] ")"
<аргумент> = [<имя> ":"] ( <выражение> | "..." <список> | <генератор> )
<генератор> = "for" ( <имя> | <образец> ) "in" <источник> ["..<" <конец>] "=>" <элемент>
```

Выражение строится из литералов, имён, полей, индексов, вызовов, операций и скобок. Для адреса и условия допустимы только выражения с соответствующим смыслом. Приоритеты и правила записи даны в разделе 3. У inline-параметра допускается только тип и статическое умолчание. Позиции и поля образца перечисляй через запятую. Операторы разделяй переводами строк.

## Как выбрать форму записи

Если операция возвращает одно значение, предпочтительна прямая запись в конечную переменную. Для нескольких выходов используй образец. Для вложенной операции проверь гарантию записи и кратность целей. Подробности ниже.

- **Лимит блоков.** Ряд события, функции или таймера вмещает до 92 блоков вместе со стартером и скобками. Разделяйте сложную логику на небольшие функции, сохраняя контекст выборки и порядок выполнения.

- **Методы типов.** Не переносите методы одного типа на другой. Например, `item.copy()` не поддерживается. Используйте только явно задокументированные методы соответствующего типа.

```cp
global saved visits: number @per(Event.player.uuid)

on PLAYER_JOIN {
    visits++
    if visits == 1 {
        Player.message("Добро пожаловать!")
    } else {
        Player.message("Визитов:", visits, separator: Separator.SPACE)
    }
}
```

## 2. Память и типы

Данные живут на плоту. У переменной есть область видимости в коде и адрес в игре. Локальное имя не гарантирует отдельную память на вызов или на игрока.

- `global score: number` доступна во всём файле. Объявляй один раз. Наверху без `=`. Внутри тела `global score = 0` делает имя общим, но записывает 0 при каждом проходе через эту инструкцию. Объявление без `=` ничего не записывает.
- `var n: number = 0` принадлежит обработчику, даже внутри ветви. Неизвестное короткое имя создаёт переменную обработчика: опечатка может создать новый адрес. Явный `var` или параметр перекрывает общее имя во всём обработчике, `_G.score` выбирает общее. Не переиспользуй имена констант. `reward.amount` читает переменную функции reward.
- `global saved wins: number` или внутри тела `saved var wins: number`. saved сохраняет значение между запусками. Без saved данные временные. Повторный вход не обнуляет автоматически память обработчика. Не сбрасывай накопления при входе. Для неизвестного состояния проверь `wins.exists()`. Для `++` отсутствующий счётчик стартует с нуля.
- Без адресного суффикса запись общая для всех целей этой привязки. `@per` и `@per(Event.player)` добавляют имя игрока события, `@per(Event.player.uuid)` — его UUID. `@per(Current)` добавляет имя текущей цели, `@per(Current.uuid)` — её UUID. Для обработки группы почти всегда нужен последний вариант. Доступны `@per(Actor.victim.uuid)` и аналогично default, entity, killer, damager, shooter, projectile. Без .uuid используется имя. Отсутствующая роль даёт пустую подстановку, возможна коллизия.
- Адрес вычисляется при каждом доступе. После смены выборки Current меняется. `@per` не меняет выборку. Порядок в объявлении: `var hits: number = 0 @per(Current.uuid) @ALL`. Сначала значение, затем адрес, затем цель действия.
- Вместо @per можно задать полный ключ `global saved wins: number @"arena_wins_%selected_uuid%"`. %selected% и %selected_uuid% относятся к цели, %player% и %player_uuid% к игроку события. Возможен динамический ключ `@"team_${team}"`. Для прямого доступа `Var("key", type: number, saved: true)` допустим и слева. Совпавшие ключи могут разделять память. Списки имеют отдельное семейство адресов, указывай `type: list`. В одном адресе не смешивай временные и saved записи. При переносе игры не меняй старые ключи и .cp.events.json.
- Типы перечислены ниже. Аннотация помогает выбрать метод и адрес, не проверяет фактическое содержимое. Без неё тип выводится из присваивания. `list<item>`, `dict<list<number>>`, `set<text>`, `list<number | text>`, `unknown`. У dict ключ текстовый, параметр описывает значение. Объединяй только совместимые семейства адресов. `if x.isType(VECTOR) { … }` уточняет неизвестный тип.

## 3. Вызовы, выражения, выходы

`Player.message("HP", Current.health, separator: Separator.SPACE)`. Сначала позиционные, затем именованные `имя: значение`. Имя нельзя указать дважды. Аргументы с пометкой named и все следующие передавай по имени. Переключатели известны при сборке. `GameMode.ADVENTURE` пишется без кавычек, boolean — `true` или `false`. Не заменяй переключатель игровой переменной.

- Для одного результата пиши `n = #queue`. Для нескольких укажи имена выходов или их позиции. Селектор с необязательным выходом допускает `point = Select.filterByRay(start: Current.eyeLocation, length: 20) { … }`.
- `Player.message("a", "b")` заполняет группу аргументов. `slots(a, b)` передаёт явную группу, `empty` оставляет пропуск: `Inventory.set(slots(8, 17), Item("arrow"))`. `[a, b]` — одно значение списка. `region(a, b)` объединяет две локации в аргумент REGION. У Blocks.fill укажи либо `region(a,b)` первым аргументом, либо именованные pos1 и pos2 без region. То же правило для метода location.inRegion и пары loc1, loc2.
- `x = y`, `+= -= *= /= %= ^=`. `x++ --x ++x x--` только отдельными командами. Приоритет арифметики от слабого к сильному: `+ -`, `* / %`, унарные знаки, степень `^`. Степени группируются справа. Скобки для ясности. Константы `pi`, `e`. Тригонометрия в радианах. У random и randint целый диапазон без верхней границы. Список математических функций ниже. `math(round(score / 2))` задаёт формулу. round округляет половины к чётному. В ANY формула может стать текстом, для числа сначала присвой результат числовой переменной. Защити деление от нуля.
- Строки в одинарных или двойных кавычках. `"Очки: ${score}, бонус: ${score * 2}"`. Для литерального ${…} экранируй доллар обратной косой чертой. В const и статических коллекциях подставляются только известные числа и текст. В игре формулы и шаблоны работают лишь там, где аргумент их раскрывает. Для вычисленного текста слева от == сначала сделай присваивание.
- В строке `%value(..., CURRENT)%` может прочитать цель события. В `Player.message("HP ${Current.health}") @ALL` доступны типизированные части без разделителя. Для сложных формул по группе сначала сохрани поле в `@per(Current.uuid)` или используй однородную арифметику с типизированными входами, например `n = Current.health + Current.foodLevel + 1 @ALL`.

```cp
global hp: number @per(Current.uuid)
on PLAYER_JOIN {
    Select.allPlayers() {
        hp = Current.health
        Player.message("HP × 2 = ${hp * 2}")
    }
}
```

### Размещение результата

Сначала выберите, куда должен попасть результат. У присваивания, параметра `call` и нативного выхода есть готовый адрес. Так, `call report(#items)` создаёт `LIST_SIZE` с выходом `report.n` и `CALL_FUNCTION`. В `call report(active == 1 ? #items : 0)` обе ветви пишут в тот же параметр. Срабатывает только выбранная ветвь.

```cp
global items: list<item> @per(Current.uuid)
global saved settings: dict<number> @per(Current.uuid)
global saved visits: number @per(Current.uuid)

function report(n: number) {
    Player.message("В сумке ", n)
}

on PLAYER_JOIN {
    visits ??= 0
    settings.damage ??= 10
    var speed = Player.sneaking() ? 1 : 3
    var damage = settings.damage ?? 10
    call report(#items)
    if #items > 0 {
        var last = items[#items]
        Player.message(items[1].material())
    }
}
```

- `??` проверяет наличие адреса, ключа DICT или положительной постоянной позиции LIST. `0` и пустая строка считаются существующими значениями. Для `??=` подходят адрес и ключ DICT. LIST требует существующей позиции при замене. Для добавления есть `append`. У проверки и чтения должны совпадать получатель и ключ. Сначала сохраните случайный индекс или меняющееся основание.
- В `?:` слева стоит условие. Нативная ветвь даёт один результат проверки на всю группу. Для индивидуального отбора используйте Select. Условия с известными числовыми границами могут свернуться при сборке. Вызов с несколькими выходами разбирайте образцом отдельно.
- Для одного получателя допустимы вложенные операции с гарантированной записью. `Player.message(#items)` стоит два действия, `Player.message(items[1].material())` три. `items[#items]` стоит два. Служебные адреса `~cp.1`…`~cp.45` существуют в памяти плота и переиспользуются после инструкции. Анализ проверяет пересечение с ключами программы. Не используйте этот диапазон в стороннем коде.
- Временные результаты требуют неизменной выборки с максимум одной целью. Они не переносятся через вызов, смену выборки или `wait`. При пустой выборке обычные действия пропускаются. Для `@ALL`, фильтра кандидатов, изменяемой коллекции или действия с условной записью задайте явный адрес. Например, перед `winner = items.random()` проверьте размер. Случайный выбор из пустого списка может оставить старое значение.
- Применяйте скобки при смешивании операторов. От слабого связывания к сильному идут `?:`, `||`, `&&`, сравнения и `in` / `not in`, `??`, `+ -`, `* / %`, унарные знаки, `^`, `! #`, вызов и доступ к члену или элементу. Степень, `??` и условный выбор группируются справа. Для отрицания сравнения пишите `!(n > 0)`.

### Образцы результатов

```cp
global saved height: number @per(Current.uuid)
global scores: list<number>
global table: dict<number>

on PLAYER_JOIN {
    var [x, _, z] = Current.location.unpack()
    { y: height } = Current.location.unpack()
    var { uuid: target, hit: point } = Current.eyeLocation.rayTrace(length: 20)
    var [first, _, third, ...tail] = scores
    var { health: hp, food } = table
    var [key, value] = table.entryAt(1)
    var profile = {team: {name: "Blue"}}
    var {team: {name}} = profile
}
```

- `var` объявляет короткие имена обработчика. Без него действуют обычные привязки, включая `_G`, сохранение и персонализацию. Для аннотации, явного ключа или `saved` сначала объявите переменную и присвойте через образец без `var`. Не направляйте два результата в один адрес.
- `[a, _, c]` выбирает первую и третью позиции. `{ x, z: depth }` эквивалентно `{ x: x, z: depth }`. У вызова порядок и имена берутся из его выходов. Один вызов `unpack` записывает сразу все запрошенные координаты. Пропуск не занимает адрес. Фиксированный набор нативных выходов не имеет остатка.
- У данных каждая выбранная позиция или ключ даёт чтение. Для вложенного образца нужны известные семейства промежуточных значений. Если вычисляемый источник может пропустить слот или требует отдельного действия, сохраните его перед несколькими чтениями. Выходы литерала из гарантированных полей можно направить сразу в переменные. Хвост `...tail` допустим последним у списка и создаёт отдельный поверхностный срез. Промах чтения даёт 0. Для вложенного результата LIST укажите явный адрес и исключите промах до чтения.
- `entryAt(i)` использует позиции словаря с 1. Для пары выполняются `keyAt` и `valueAt`, для `{value: v}` только второе действие. Индекс пары должен оставаться неизменным. При промахе действуют нативные правила этих двух операций.
- `a, b = b, a` меняет местами скалярные значения по постоянным адресам за три записи. Компилятор сохраняет только затираемые источники. Допустимы известные скалярные адреса и простые числа или строки. Записи последовательны, общей транзакции нет.

## 4. События, таймеры и функции

- `on PLAYER_CHAT { … }` — точное имя из раздела событий. `on PLOT_DATA_TRANSFER(channel: "scores") { … }` требует канал. Имена функций, таймеров и каналов 1…256 символов. Для функции или таймера с пробелами используй кавычки и при объявлении, и при обращении.
- `PLAYER_JOIN` повторяется при /play. `PLOT_WORLD_STARTS` может наступать после входов при переходе в игру. Отдели однократную инициализацию от сброса состояния конкретного игрока. Для команды чата удобно `#start`. В отменяемом событии вызывай `Event.cancel()` синхронно до ожиданий. Не меняй событие после отсрочки.
- `loop clock every 20 ticks { … }`, `start clock`, `stop clock`. До 18 разных имён через запятую образуют один блок, например `start clock, hint`. Единицы ticks, seconds, minutes (1, 20, 1200 тиков). Период известен при сборке, даёт целое 5…2147483647 тиков. Таймер наследует событие первого успешного запуска. Каждый проход начинает со всех играющих. Общий счётчик без ограничения целей изменится по разу на каждого! Для одного общего шага при наличии игроков начни с `Select.randomPlayer()`. При пустом онлайне обычная запись не пройдёт. stop останавливает будущие проходы.
- `wait 1` (тики), `wait 2 seconds`, `wait(3)`. От 0 до 30 минут, дробная длительность округляется вниз до перевода в тики. Откладывает остаток текущего списка. Внутри ветки или вызываемой функции не задерживает внешнее продолжение. Новый проход таймера может пересечься с ожидающим. После ожидания заново проверь фазу, участие и актуальность запуска.
- `function reward { … }` и `call reward`. Функция получает контекст события и копию выборки. Не дописывай @ALL к call, задай выборку до вызова. Пустой вход пропускает обычный вызов. Функция не возвращает выражение.
- `function reward(amount: number = 1) { … }`. У каждого параметра обязателен тип. Пример порядка модификаторов: `saved amount: number @per = 1`. Значение по умолчанию только статическое. Параметры — обычные переменные функции с общей памятью. При передаче игрового результата как аргумента call он может записываться прямо в параметр. `call reward(5)` записывает 5 перед вызовом. `call reward(amount: 5) next_tick` записывает сейчас, запускает на следующем тике. Другой вызов способен перезаписать параметры до чтения. Явные аргументы записываются в порядке написания, потом пропущенные статические значения по умолчанию в порядке объявления.
- `call reward` использует текущую память. Скобки означают передачу аргументов. Укажи каждый обязательный параметр один раз. `call reward()` подходит, если обязательных параметров нет.
- `inline function announce(msg: text) { Player.message(msg) @ALL }` вызывай как `announce("Старт")` отдельной командой. Тело раскрывается на месте, без собственного ряда. Не используй call, рекурсию, at, saved или адрес на inline-параметре. Аргумент читается при каждом использовании, для записи передай переменную. Локальный var тела общий для раскрытий. Выборки и wait влияют на вызывающий список. Глубина раскрытия до 128. Избегай больших вложенных раскрытий, есть дополнительный лимит 65536 на разрастание кода ряда.

У функции с `=>` одно выражение. Оно может задавать значение, условие, несколько выходов, литерал или адрес. Тело начинается сразу после стрелки либо на следующей строке. Фигурные скобки после стрелки задают словарь. Подстановка сохраняет область объявления и область каждого переданного аргумента. Если результат действия нужен несколько раз, запишите его в переменную до раскрытия.

```cp
inline function low(h: number) => 0 < h <= 12
inline function parts(p: location) => p.unpack()
inline function offsetY(p: location, dy: number) => p.offset(y: dy)
inline function snapshot() => {health: Current.health, food: Current.foodLevel}
inline function balance(id: text) => Var("balance_${id}", saved: true)

on PLAYER_JOIN {
    var high = offsetY(Current.location, 2)
    var [x, _, z] = parts(high)
    var state = snapshot()
    if low(Current.health) { balance(Current.uuid) += 100 }
    Select.playersWhere(low(Current.health) && Player.sneaking()) {
        Player.heal(2)
    }
}
```

```cp
global saved points: number @per(Current.uuid)
function reward(amount: number = 1) {
    points += amount
}
on PLAYER_JOIN {
    call reward()
    Player.message("Очки:", points)
}
```

В этом таймере одна цель уменьшает общий счётчик. Остановка внутри ветви предотвращает новые проходы.

```cp
global remaining: number
on PLAYER_CHAT {
    if Event.chatMessageEquals("#go") {
        Event.cancel()
        if remaining < 1 {
            remaining = 10
            start clock
        }
    }
}
loop clock every 20 ticks {
    Select.randomPlayer()
    remaining--
    if remaining <= 0 {
        stop clock
        Player.message("Старт!") @ALL
    }
}
```

## 5. Условия, роли и выборки

`if условие { … } else if условие { … } else { … }`. Можно оборачивать условие в скобки. `!` инвертирует, `&&` сильнее `||`, вычисление короткое слева направо. Сложная ветка может увеличить ширину ряда. `< <= > >=` числовые. `== !=` различают число и текст, регистр важен. `if phase in [1, 2]` и `not in` проверяют 1…27 кандидатов. `if x in queue` проверяет элемент LIST или SET. У DICT проверяется ключ. У локации `if Current.location in region(a,b)` проверяет попадание в область. Условие API в разделе ниже начинается с if. Внутри предиката само слово if опускай. Логическое отрицание пиши перед условием, а не перед числом.

- `Current.health` — поле цели текущего узла или кандидата отбора. `Event.chatMessage` — данные исходного события. Смотри доступные Event.* у события. `Actor.victim.health` — то же поле Current у конкретного участника. Для любого поля Current доступна форма Actor.роль.поле при наличии этой роли. Event.player в @per обозначает источник адреса. Не выдумывай цепочки вида Event.player.health.
- Выборка — группа целей. Действие обычно выполняется для каждой подходящей цели, обычная запись при пустой группе пропускается. Общий счётчик на трёх целях увеличится трижды. `Player.message("Старт") @ALL` меняет цель одного действия. Суффикс цели пишется в конце действия или после условия перед `{`. Цель проверки не задаёт цели её тела.
- `if` даёт один итог на группу. `any` достаточно одной, `all` проверяет всех, `first` берёт первую. Результат на пустой группе указан как empty, отрицание меняет и его. У `in` достаточно одного совпадения, пустая группа даёт false.
- Чтобы выполнить действие для каждого подходящего игрока, пиши `Select.playersWhere(условие) { … }`. Новый отбор идёт по плоту, `Select.addPlayersWhere(условие)` добавляет к группе, `Select.filter(условие)` сужает уже выбранных. Для условий о мобах используй соответствующий вид выборки.
- `Select.allPlayers() { … }` восстанавливает внешнюю выборку при выходе из блока. Без скобок `Select.allPlayers()` меняет группу до конца текущего списка. У вложенных ветвей есть тонкость: следующие обычные действия внешнего списка используют его группу, но тело следующей ветви или wait может взять последнюю выполненную выборку строки. Предпочитай блоки и задавай нужные цели явно.
- `n = Select.countPlayersWhere(Player.sneaking())` сохраняет внешнюю выборку. Только прямое присваивание в фиксированный скалярный адрес без @per, динамического ключа и цели на присваивании. Если вход пуст, n не изменится. Если вход непуст и совпадений нет, n станет 0. Аналогично для мобов и сущностей.

`0 < Current.health <= 12` и `12 >= Current.health > 0` используют один `IF_VARIABLE_COMPARE_NUMBER`. Поддерживаются ровно две границы одного направления. Равенства одной устойчивой переменной с константами через `||` и неравенства через `&&` могут заполнить одну группу сравнения.

`Select.playersWhere(P && Q)` сначала отбирает по P, затем фильтрует оставшихся по Q. Аналогично работает `Select.filter`. Дополнительная часть стоит одного фильтра. У добавляющей выборки фильтр затронул бы прежних участников. Для неё оставьте одиночный предикат. Произвольное `||` в отборе не поддерживается. `if P && Q` проверяет группу целиком и может иметь другой смысл.

```cp
global saved coins: number @per(Current.uuid)
on PLAYER_CHAT {
    if Event.chatMessageEquals("#bonus") {
        Event.cancel()
        Select.playersWhere(Player.sneaking()) {
            Select.filter(Current.health >= 10) {
                coins += 1
                Player.message("Баланс:", coins)
            }
        }
    }
}
```

## 6. Данные и коллекции

- Конструкторы: `Location(x,y,z,yaw?,pitch?)`, `Vector(x,y,z)`, `Item(id,count?,components?)`, `Potion(id,duration?,amplifier?)`, `Particle(id)`, `Entity(id)`, `Component(value)`. Знак ? здесь и в справочнике означает необязательный параметр. Используй строковые ID ресурсов в нижнем регистре, например `Item("minecraft:stone", 4)`. Для BLOCK обычно передают Item. Количество 1…6400. Компоненты предмета — объект или строка SNBT до 65536 символов. Для Component подходит `Component({text: "Привет"})`. Задавай известные при сборке аргументы. В объектах компонентов поддерживаются вложенные объекты и массивы. Для игровых координат можно присвоить `v = Vector(Current.health, 0, 1)`. Для динамической локации измени известную через .withCoordinates(...) или .offset(...) с записью результата. У Potion длительность и усилитель — целые 0…2147483647.
- `[1, 2]` и `List(1, 2)` — список. `Map({bread: 2})` или `Map([["bread", 2]])` — словарь. `Set(1, 2)` — множество. Конструкторы List, Map и Set требуют известных значений. Прямые литералы `[]` и `{}` при записи допускают игровые данные. При присваивании списки и словари передаются по ссылке. Метод .copy() копирует внешнюю коллекцию, вложенные могут остаться общими.
- `x = items[i]` читает список с 1, дробная часть отбрасывается. Промах даёт 0. `items[i] = x` заменяет существующий элемент. Индекс ≤1 заменяет первый. Пустой список или позиция за концом при замене — ошибка игры. Для добавления `items.append(x)`. Слоты инвентаря обычно с 0, активная панель 0…8. Player.setItemCooldown работает по материалу предмета, время в тиках.
- `price = prices[key]`, `prices[key] = 4`. Текстовые ключи чувствительны к регистру. Промах даёт 0, для отличия от реального нуля проверяй `prices.hasKey(key)`. Запись добавляет или обновляет. Проверяй границы перед составной записью.
- `scores.sort()` меняет исходный список, `ordered = scores.sorted()` пишет результат в ordered. Для пустой коллекции .random() может оставить старое значение. Проверяй размер отдельной командой. Методы множества union, intersect, difference изменяют получателя.

Поле `stats.health` означает `stats["health"]`. Метод `stats.size()` и ключ `stats.size` различаются. Для локации доступны `x`, `y`, `z`, `yaw`, `pitch`, для вектора `x`, `y`, `z`. Компоненты читаются через нативную операцию. `#` возвращает размер LIST, DICT, SET или длину TEXT. При неоднозначном типе укажите аннотацию.

`stats.team.kills++` и `stats.team.hp ??= 10` изменяют существующий вложенный словарь по ссылке. Убедись, что промежуточная коллекция существует. `scores[i] += 2` требует устойчивого индекса и существующей позиции. Обычно это чтение, изменение и запись. `items[-1]` сохраняет нативный промах при чтении. Для последнего элемента используйте `items[#items]`. Составная запись по заведомо неположительному индексу отклоняется из-за различий чтения и записи. Числовой промах при выходе в пространство LIST требует отдельной серверной проверки.

### Литералы, объединение и срезы

```cp
global defaults: dict<number>
global custom: dict<number> @per(Current.uuid)
global items: list<item>
global rewards: list<item>

on PLAYER_JOIN {
    var stats = {name: Current.name, health: Current.health}
    var values = [Current.health, Current.foodLevel]
    var combined = [...items, ...rewards, Item("stone")]
    var settings = {...defaults, ...custom, health: 20}
    var middle = values[2..<4]
    stats.health += 1
}
```

Известные значения передаются одним литералом. Для динамической коллекции нужен адрес назначения. LIST заполняется группами до 27 входов. Отсутствующие значения пропускаются. DICT можно заполнить одним действием для 1…9 заведомо присутствующих пар. Если пропуск способен сдвинуть значения относительно ключей, компилятор формирует пары отдельно через `put`. Последующие объединения обновляют совпавшие ключи. Повтор явного ключа в одном литерале считается ошибкой.

`...` внутри коллекции копирует или добавляет содержимое. Вложенные значения могут разделять память. Прямое присваивание коллекции сохраняет ссылку. Назначение для построения и среза должно быть независимо от источников. Компилятор отклоняет совпадающие адреса и обнаруженные общие ссылки. Совпадение через данные плота или после отсрочки проверяйте самостоятельно. У копирования и слияния действуют нативные лимиты объёма и бюджета элементов.

Для `xs[a..<b]` нужны известные целые границы `1 ≤ a ≤ b ≤ 2147483647`. Результат включает доступные позиции от a до b без b. При равных границах получится пустой список. Для игрового источника обычно нужны копия и сохранение префикса до b−1. Затем убираются первые a−1 элементов. Для одного или двух достаточно удаления по индексу, для большего числа нужны размер и удаление ограниченного диапазона. Итого до четырёх действий. Литеральный срез вычисляется при сборке.

```cp
global saved bag: list<text> @per(Event.player.uuid)
on PLAYER_JOIN {
    bag ??= []
    bag.append("start")
    n = #bag
    if n > 0 {
        last = bag[n]
        Player.message(last)
    }
}
```

## 7. Вычисления при сборке

- `const N = 4` объявляет значение, известное до запуска. Можно ссылаться на другие константы без циклов. `const WAND = Item("stick").withName("Жезл").withLore(["ПКМ"])`. withLore задаёт всё описание известного предмета, до 256 известных строк без переносов и игровых подстановок. Цепочка допустима, пока промежуточные результаты известны при сборке. Для операции с возможным пропуском записи укажи явный выход.
- `for i in 0..<N => выражение` раскрывает целые от 0 до N без N. `for item in ITEMS => выражение` перебирает известный список по порядку. Это генерация элементов при сборке. `...ITEMS` разворачивает один уровень. Можно смешивать с элементами внутри `[]`, List, Set, slots и перечня in. Map принимает список пар с уникальными текстовыми ключами. В slots на месте сгенерированного аргумента возможно чтение поля или Var во время игры.
- Не более 4096 элементов на последовательность и 65536 на файл. После раскрытия действует лимит конкретной группы ×N. Пустая группа не заполняет обязательный вход.

При известной форме аргументов разрешено раскрывать последовательность прямо в позиционный хвост, именованную многослотовую группу и параметры функции. `...` раскрывает один уровень. Для пропусков, отдельных групп и группы перед следующим позиционным входом используйте `slots`. Игровой LIST нельзя превратить в неизвестное заранее количество аргументов.

```cp
const KIT = [Item("stone"), Item("paper")]
const PADS = [Location(2, 64, 3), Location(5, 64, 8)]
const PAIRS = [["a", 1], ["b", 2]]
const LABELS = [for [key, value] in PAIRS => "${key}=${value}"]

on PLAYER_JOIN {
    if Player.near(locations: ...PADS, range: 3) {
        Player.giveItems(...KIT, Item("bread"))
    }
    Player.message(...LABELS)
}
```

Источник генератора и форма образца известны при сборке. Тело может читать игровые поля при построении динамического списка или группы слотов. Пропущенное поле образца генератора диагностируется при сборке.

```cp
const POINTS = [for i in 0..<4 => Location(i * 2, 64, 0)]
const ABOVE = [for p in POINTS => p.offset(y: 1)]
on PLAYER_JOIN {
    Blocks.set(block: Item("stone"), at: ...ABOVE)
}
```

## 8. Перечисления, модули и пределы

- `enum Phase { IDLE, WAITING, PLAYING }` задаёт 0, 1, 2. Допустимы явные значения `enum Price { APPLE = 5, BREAD = 8 }`. После целого нумерация продолжается, после другого значения задавай следующее явно. `global phase: Phase`. Аннотация даёт подсказку о группе, не проверяет каждое значение во время игры. Сравнивай с `Phase.IDLE`.
- В нескольких файлах: в reward.cp объяви `export function grant { … }`, в начале main.cp — `import { grant } from "./reward.cp"`, внутри обработчика `call grant`. Для одних событий `import {} from "./events.cp"`. Относительные пути ./ или ../, расширение .cp обязательно. Экспортируются global, const, enum, function и loop. Циклы запрещены. Допустим `import { grant as pay } from "./reward.cp"` и `call pay`. Псевдоним локален и сохраняет нативные имена и адреса. Импорты модуля не становятся видны его потребителям автоматически. Обработчики всех зависимостей входят в одну программу, каждый модуль один раз. Избегай совпадений имён даже у закрытых объявлений.
- Событие, обычная функция или таймер занимают ряд. 23 ряда на этаж, до 92 блоков в ряду, включая стартер и скобки. `on PLAYER_JOIN at 0 { … }`, `function f at 1 { … }`, `loop clock every 20 ticks at 2 { … }`. Позиция с нуля: этаж × 23 + ряд, оба с нуля. Явные позиции уникальны, остальные занимают свободные места. События одного вида исполняются в порядке размещения.
- Длина игрового ключа 1…1024. Стоимость за 5 тиков зависит от веток, целей и перекрытия запусков. Отдельно действуют ограничения плота на блоки, сущности, память и сообщения. Выноси длинные части в функции, учитывая изменение поведения wait. Для больших объёмов работы делай ограниченные порции и храни прогресс явно.

## 9. Чтение справочника

Сигнатуры — шаблоны. Не копируй типы, метки после #, ×, ?, → или слово if внутрь вызова. `List.get` — вызов пространства имён. `list.get` — метод, замени list на имя списка. `Current.health` — поле без скобок. Заглавными буквами обозначен тип входа: NUMBER → number, MAP → dict, ANY → любой, VARIABLE → адрес, CONDITION → предикат. Пометка player у поля требует игрока. При `literal=имя` подстановки в тексте этого входа читаются буквально. Передай готовое значение через переменную.

- `→ T` запиши результат в переменную. `→ { … }` перечисляет выходы для образца слева от `=`. `mut` меняет получателя, `[изменяется]` — переданный адрес. `const` доступно только при сборке, `fold` возможно вычисление при известных входах и определённом результате. `miss=0` или `miss=AIR` — значение при промахе. `maySkip` запись может пропускаться.
- `×N` вместимость группы. `...parts` допускает несколько позиционных аргументов в этой группе без slots. `named=separator` означает, что separator и всё после него передаются по имени. Пример вызова: `Player.message("A", "B", separator: Separator.SPACE)`.
- В строке `Separator=NONE*|SPACE|NEW_LINE` пиши `Separator.SPACE`, звёздочка отмечает документированное умолчание. Переопределение после #, например `hand=ANY*|MAIN|OFF|BOTH`, заменяет набор для этого параметра. Для boolean и MARKER пиши само значение без префикса.
- После имени события указана исходная цель по-английски. `cancel` разрешает отмену. Затем перечислены известные роли и данные. Наличие роли зависит от конкретного события. `event` изменяет событие до отсрочки. Без особой отметки действие обычно для каждой цели, `once` — один раз даже без целей, `first` читает первую. `entity` использует вторую группу суффиксов целей. У Select и управления нет суффикса цели. Для условий `empty` обозначает итог при пустой группе.

<!-- BEGIN GENERATED DSL -->
## Creative+ 13.0.0 · Minecraft Java 1.21.11

Несколько выходов в порядке образца отмечены стрелкой и фигурными скобками. У entryAt каждое выбранное поле стоит одного чтения.

```text
Типы: number text item location vector potion particle component entityType list dict set unknown
Математика: sin(a) cos(a) tan(a) ctg(a) asin(a) acos(a) atan(a) atan2(a,b) sinh(a) cosh(a) tanh(a) rad(a) deg(a) sqrt(a) cbrt(a) abs(a) log(a) log2(a) log10(a) exp(a) ceil(a) floor(a) sign(a) round(a) pow(a,b) min(a,b) max(a,b) mod(a,b) fact(a) clamp(a,b,c) lerp(a,b,c) dist(a,b) randint(a,b) random(a,b) randfloat(a,b)
Цели: @SELECTION @DEFAULT @RANDOM @ALL @KILLER @DAMAGER @SHOOTER @VICTIM
Цели entity: @CURRENT @DEFAULT @DEFAULT_ENTITY @KILLER @DAMAGER @SHOOTER @PROJECTILE @VICTIM @RANDOM_ENTITY @ALL_MOBS @ALL_ENTITIES @LAST_LIVING_ENTITY
Actor: default entity killer damager shooter projectile victim lastLiving

Переключатели
Separator=NONE*|SPACE|NEW_LINE
SoundCategory=MASTER*|MUSIC|RECORDS|WEATHER|BLOCKS|HOSTILE|FRIENDLY|PLAYERS|AMBIENT|VOICE
EmptySlots=CLEAR*|KEEP
boolean=false*|true
Hand=MAIN*|OFF
MenuType=CHEST*|DISPENSER|DROPPER|FURNACE|ENCHANTING|BREWING|ANVIL|BEACON|HOPPER|SHULKER_BOX
MenuEdge=TOP*|BOTTOM
TeleportMode=POSITION_AND_VIEW*|POSITION_ONLY|VIEW_ONLY
ParticleSpacing=COUNT*|DISTANCE
AngleUnit=DEGREES*|RADIANS
ParticleCube=FILLED*|FACES|EDGES
GameMode=CREATIVE*|SURVIVAL|ADVENTURE|SPECTATOR
HurtAnimation=NORMAL*|CRITICAL|MAGIC_CRITICAL
Billboard=FIXED*|VERTICAL|HORIZONTAL|CENTER
TextAlignment=CENTER*|LEFT|RIGHT
ItemTransform=STANDARD*|THIRD_PERSON_LEFT|THIRD_PERSON_RIGHT|FIRST_PERSON_LEFT|FIRST_PERSON_RIGHT|HEAD|INVENTORY|GROUND|FIXED
RotationMode=SET*|ADD_WORLD|ADD_LOCAL
RotationSide=AFTER_SCALE*|BEFORE_SCALE
UpdateMode=SET*|ADD
EventRole=DEFAULT*|ENTITY|KILLER|DAMAGER|SHOOTER|PROJECTILE|VICTIM
SelectionKind=PLAYERS*|MOBS|NON_PLAYERS
DistanceOrder=NEAREST*|FARTHEST
TreeType=OAK*|BIG_OAK|DARK_OAK|SWAMP_OAK|BIRCH|TALL_BIRCH|ACACIA|SPRUCE|TALL_SPRUCE|GIANT_SPRUCE|JUNGLE_BUSH|SMALL_JUNGLE|BIG_JUNGLE|JUNGLE_COCOA|RED_MUSHROOM|BROWN_MUSHROOM|CHORUS
Note=G*|A|B|C|D|E|F
Accidental=FLAT*|NATURAL|SHARP
SpawnerParameter=DELAY*|MIN_DELAY|MAX_DELAY|COUNT|RANGE|MAX_NEARBY|PLAYER_RANGE
Weather=CLEAR*|RAIN|THUNDERSTORM
TimeUnit=TICKS*|SECONDS|MINUTES
WorldTimeUnit=HOURS*|TICKS
GameRule=FIRE_SPREAD*|MOB_GRIEFING|MOB_DROPS|BLOCK_DROPS|ENTITY_DROPS|NATURAL_REGENERATION|DAYLIGHT_CYCLE|RANDOM_TICK_SPEED|WEATHER_CYCLE
Difficulty=PEACEFUL*|EASY|NORMAL|HARD
BossbarColor=RED*|BLUE|YELLOW|GREEN|PINK|WHITE|PURPLE
BossbarStyle=SOLID*|SEGMENTS_6|SEGMENTS_10|SEGMENTS_12|SEGMENTS_20
RayCollision=BLOCKS_AND_ENTITIES*|BLOCKS|ENTITIES
ItemProperty=NAME*|DURABILITY|AMOUNT
ItemFlag=HIDE*|KEEP|SHOW
HeadSource=PLAYER*|TEXTURE
TagType=TEXT*|NUMBER
TextRange=REMOVE*|KEEP
TextCase=UPPER*|LOWER|SWAP
ClickAction=SUGGEST*|OPEN_URL
Rounding=HALF_UP*|DOWN|UP
TimestampFormat=DATE_TIME*|DATE|TIME|DAY_TIME|CUSTOM
LocationAxis=X*|Y|Z|YAW|PITCH
RoundAxes=XYZ*|XZ|Y
BlockPoint=CENTER*|CORNER
Axis=X*|Y|Z
SortOrder=ASCENDING*|DESCENDING
RemoveMatch=FIRST*|LAST|ALL
ListRange=KEEP*|REMOVE
DictOrder=KEY*|VALUE
Comparison=GT*|GTE|LT|LTE
RegionMatch=OVERLAP*|CONTAINS
Match=ANY*|ALL
MARKER=TEXT*|NUMBER|LOCATION|VECTOR|POTION|PARTICLE|ITEM|TEXT_COMPONENT
MouseButton=LEFT*|RIGHT
Interaction=RIGHT_CLICK*|LEFT_CLICK|RIGHT_CLICK_AIR|RIGHT_CLICK_BLOCK|LEFT_CLICK_AIR|LEFT_CLICK_BLOCK|PHYSICAL
PlotPermission=WHITELIST*|BUILD|EDIT_CODE|FLY

События
on PLAYER_JOIN the player who joined
on PLAYER_QUIT the player who leaves
on PLAYER_REJOIN the player who typed /play
on PLAYER_BLOCK_INTERACT the player cancel Event.item Event.block Event.blockLocation Event.interactAction Event.blockFace
on PLAYER_RIGHT_CLICK the player cancel Event.item Event.block Event.blockLocation
on PLAYER_LEFT_CLICK the player cancel Event.item
on PLAYER_RIGHT_CLICK_ENTITY the player who clicked cancel Actor.entity Actor.victim
on PLAYER_LEASH_ENTITY the player cancel Actor.entity Actor.victim Event.item
on PLAYER_TAME_ENTITY the player who tamed cancel Actor.entity Actor.victim Event.item
on PLAYER_BLOCK_PLACE the player cancel Event.block Event.blockLocation Event.blockFace
on PLAYER_BLOCK_BREAK the player cancel Event.block Event.blockLocation Event.blockFace
on PLAYER_FISHING the fishing player cancel Actor.victim Event.fishingState Event.fishingCaught Event.item
on PLAYER_BLOCK_DAMAGE the player cancel Event.block Event.blockLocation
on PLAYER_EXPERIENCE_CHANGE the player Event.expAmount
on PLAYER_LEVEL_CHANGE the player Event.oldExperienceLevel Event.newExperienceLevel
on PLAYER_VOTE the player who liked the world
on PLAYER_GOLD_TRANSACTION the paying player Event.creativeCoinTransactionAmount Event.creativeCoinTransactionName Event.creativeCoinTransactionDisplayName
on PLAYER_AD the player who bought the ad
on PLAYER_BUY_POINTS the player who bought points Event.pointsPurchaseAmount
on PLAYER_SNEAK the player cancel
on PLAYER_UNSNEAK the player cancel
on PLAYER_SPRINT the player cancel
on PLAYER_STOP_SPRINT the player cancel
on PLAYER_JUMP the player cancel Event.oldLocation Event.newLocation
on PLAYER_MOVE the player cancel Event.oldLocation Event.newLocation
on PLAYER_TURNS_AROUND the player cancel
on PLAYER_HORSE_JUMP the player riding the horse Actor.entity
on PLAYER_INVENTORY_OPEN the player
on PLAYER_INVENTORY_CLOSE the player Event.closeInventoryReason
on PLAYER_CLICK_INVENTORY the player cancel Event.item Event.clickedItem Event.clickedSlot Event.inventoryClickType Event.cursorItem Event.inventoryAction Event.slotType Event.clickedInventoryType
on PLAYER_DRAG_INVENTORY the player cancel Event.item Event.inventoryDragType
on PLAYER_PICKUP_ITEM the player cancel Event.item
on PLAYER_DROP_ITEM the player cancel Event.item
on PLAYER_SWAP_HANDS the player cancel Event.item
on PLAYER_CHANGE_SLOT the player cancel Event.newSlot Event.oldSlot
on PLAYER_CRAFT_ITEM the player cancel Event.item
on PLAYER_FURNACE_EXTRACT the world default (NOT the player who took the items) Event.block Event.blockLocation Event.item
on PLAYER_DAMAGE_ITEM the player cancel Actor.entity Event.item Event.itemDamage
on PLAYER_BREAK_ITEM the player Event.item
on PLAYER_ITEM_MEND the player cancel Actor.entity Actor.victim Event.item Event.expAmount
on PLAYER_EDIT_BOOK the player cancel Actor.entity
on PLAYER_MANIPULATE_ARMOR_STAND the player cancel Actor.entity Actor.victim Event.item Event.armorStandItem Event.armorStandEquipmentSlot
on PLAYER_TAKE_DAMAGE the damaged player cancel Actor.damager Actor.shooter Actor.projectile Actor.victim Event.damage Event.finalDamage Event.damageReason
on PLAYER_TAKE_FALL_DAMAGE the damaged player cancel Event.damage Event.finalDamage Event.damageReason
on PLAYER_DEATH the player who died Event.damageReason
on PLAYER_DAMAGE_PLAYER the attacking player cancel Actor.damager Actor.victim Event.damage Event.finalDamage Event.damageReason
on PLAYER_PROJECTILE_DAMAGE the player who was hit cancel Actor.entity Actor.damager Actor.shooter Actor.projectile Actor.victim Event.damage Event.finalDamage Event.damageReason
on PLAYER_KILL_PLAYER the killer (a player) Actor.killer Actor.victim Event.damageReason
on PLAYER_DAMAGE_MOB the attacking player cancel Actor.entity Actor.damager Actor.victim Event.damage Event.finalDamage Event.damageReason
on PLAYER_DAMAGE_MOB_BY_PROJECTILE the shooting player cancel Actor.entity Actor.damager Actor.shooter Actor.projectile Actor.victim Event.damage Event.finalDamage Event.damageReason
on PLAYER_KILL_MOB the killer (a player) Actor.entity Actor.killer Actor.victim Event.damageReason
on PLAYER_KILL_MOB_BY_PROJECTILE the shooting player Actor.entity Actor.killer Actor.victim Event.damageReason
on PLAYER_CHANGE_VELOCITY the player cancel Event.velocity
on PLAYER_PICKUP_EXPERIENCE the player cancel Actor.entity Actor.victim Event.expAmount
on PLAYER_CHAT the player who wrote cancel Event.chatMessage
on PLAYER_LAUNCH_PROJECTILE the player who launched cancel Actor.projectile
on PLAYER_CONSUME_ITEM the player cancel Event.item
on PLAYER_FOOD_LEVEL_CHANGE the player cancel Event.item
on PLAYER_RESOURCE_PACK the player Event.resourcePackStatus
on PLAYER_BREED_ENTITIES the player who fed the animals cancel Actor.victim Event.fatherUuid Event.motherUuid Event.item Event.expAmount
on PLOT_WORLD_STARTS the world default
on PLOT_WORLD_STOPS the world default
on PLOT_DATA_TRANSFER(channel: TEXT) the world default
on PLOT_BLOCK_IGNITE the entity that started the fire (empty if a block started it) cancel Event.block Event.blockLocation Event.igniteReason
on PLOT_BLOCK_BURN the world default cancel Event.block Event.blockLocation
on PLOT_BLOCK_FADE the world default cancel Event.block Event.blockLocation
on PLOT_PISTON_EXTEND the world default cancel Event.block Event.blockLocation Event.blockFace
on PLOT_PISTON_RETRACT the world default cancel Event.block Event.blockLocation Event.blockFace
on PLOT_BLOCK_EXPLODE the world default cancel
on PLOT_LEAVES_DECAY the world default cancel
on PLOT_STRUCTURE_GROW the world default cancel Event.block Event.blockLocation Event.treeType
on PLOT_BLOCK_GROW the world default cancel Event.block Event.blockLocation
on PLOT_BLOCK_FROM_TO the world default cancel Event.block Event.blockLocation
on PLOT_BLOCK_BREW the world default cancel Event.block Event.blockLocation Event.item
on PLOT_BREWING_STAND_FUEL the world default Event.block Event.blockLocation Event.item Event.brewingStandFuelPower
on PLOT_BLOCK_FORM the world default cancel Event.block Event.blockLocation
on PLOT_BLOCK_SPREAD the world default cancel Event.block Event.blockLocation
on PLOT_BLOCK_PHYSICS the world default cancel Event.block Event.blockLocation
on PLOT_PORTAL_CREATE the world default cancel Event.block Event.blockLocation
on PLOT_NOTE_PLAY the world default cancel Event.block Event.blockLocation
on PLOT_BLOCK_DISPENSE the world default cancel Event.block Event.blockLocation Event.item Event.velocity
on PLOT_CAULDRON_LEVEL_CHANGE the entity that changed the cauldron (empty if none, for example rain or dripstone) cancel Event.block Event.blockLocation Event.cauldronWaterLevelChangeReason Event.cauldronWaterLevelChangeOldLevel Event.cauldronWaterLevelChangeNewLevel
on PLOT_SIGN_CHANGE the world default (not the player who edited the sign) cancel Event.block Event.blockLocation
on PLOT_BLOCK_EXP the world default Event.block Event.blockLocation Event.expAmount
on PLOT_INVENTORY_MOVE_ITEM the world default Event.block Event.blockLocation Event.item
on PLOT_FURNACE_SMELT the world default cancel Event.block Event.blockLocation Event.item Event.furnaceSourceItem Event.furnaceResultItem
on PLOT_FURNACE_BURN the world default Event.block Event.blockLocation Event.item Event.furnaceBurnTime
on ENTITY_TAKE_DAMAGE the damaged entity (a non-player living entity) cancel Actor.damager Actor.shooter Actor.projectile Actor.victim Event.damage Event.finalDamage Event.damageReason
on ENTITY_DAMAGE_PLAYER the damaged player cancel Actor.damager Actor.shooter Actor.projectile Actor.victim Event.damage Event.finalDamage Event.damageReason
on ENTITY_DAMAGE_ANOTHER_ENTITY the damaged entity (can be a player) cancel Actor.damager Actor.shooter Actor.projectile Actor.victim Event.damage Event.finalDamage Event.damageReason
on ENTITY_DEATH the dead entity (never a player) Actor.damager Actor.shooter Actor.projectile Actor.victim Event.damage Event.damageReason Event.expAmount
on ENTITY_DEATH_BY_PROJECTILE the dead entity (can be a player) cancel Actor.killer Actor.victim Event.damageReason
on ENTITY_DEATH_BY_ANOTHER_ENTITY the dead entity (can be a player) cancel Actor.killer Actor.victim Event.damageReason
on ENTITY_KILL_PLAYER the killed player Actor.killer Actor.victim Event.damageReason
on ENTITY_KNOCKBACK_BY_ENTITY the entity that is pushed (can be a player) Actor.damager Actor.shooter Actor.projectile Actor.victim Event.acceleration Event.damage Event.finalDamage Event.damageReason
on ENTITY_SPAWN the spawned entity cancel Event.entitySpawnReason
on ENTITY_REMOVE_FROM_WORLD the removed entity
on ENTITY_PATH_FIND the mob cancel Event.block Event.blockLocation
on ENTITY_TARGET the mob that chooses a target cancel Actor.victim Event.entityTargetReason
on ENTITY_TELEPORT the teleporting entity (not players) cancel Event.oldLocation Event.newLocation
on ENTITY_RESURRECT the entity that would die (can be a player) cancel Actor.killer Actor.victim Event.damageReason
on ENTITY_REGAIN_HEALTH the healed entity (can be a player) cancel Event.regainHealthAmount Event.regainHealthReason
on ENTITY_EXPLODE the exploding entity cancel
on ENTITY_ZAP the NEW entity that will replace the struck one cancel Actor.victim
on ENTITY_CREEPER_POWER_EVENT the creeper cancel
on ENTITY_VEHICLE_CREATE the new vehicle cancel
on ENTITY_ENTER_VEHICLE the entity that gets in (can be a player) cancel Actor.victim
on ENTITY_EXIT_VEHICLE the entity that gets out (can be a player) cancel Actor.victim
on ENTITY_VEHICLE_BLOCK_COLLISION the vehicle Event.block Event.blockLocation
on ENTITY_VEHICLE_ENTITY_COLLISION the vehicle cancel Actor.victim
on ENTITY_VEHICLE_TAKE_DAMAGE the vehicle cancel Actor.damager Actor.shooter Actor.projectile Actor.victim Event.damage
on ENTITY_PROJECTILE_LAUNCH the projectile cancel Actor.shooter Actor.projectile
on ENTITY_PROJECTILE_HIT_BLOCK the world default (NOT the projectile) Event.block Event.blockLocation Event.blockFace
on ENTITY_PROJECTILE_HIT_ENTITY the projectile Actor.damager Actor.shooter Actor.projectile Actor.victim Event.damage Event.damageReason
on ENTITY_SHOOT_BOW the shooter (a mob or a player) cancel Event.item
on ENTITY_INTERACT none cancel Event.block Event.blockLocation
on ENTITY_CHANGE_BLOCK the entity that changes the block cancel Event.block Event.blockLocation
on ENTITY_BLOCK_FORM the entity that forms the block cancel Event.block Event.blockLocation
on ENTITY_BLOCK_STARTED_FALLING the entity cancel Event.block Event.blockLocation
on ENTITY_BLOCK_FINISHED_FALLING the entity cancel Event.block Event.blockLocation
on ENTITY_BREAK_DOOR the entity (a zombie or similar) cancel Event.block Event.blockLocation
on ENTITY_HANGING_BREAK the hanging entity (painting, item frame, lead knot) cancel Event.hangingBreakReason
on ENTITY_PICKUP_ITEM the mob that picks up (never a player) cancel Event.item
on ENTITY_INVENTORY_PICKUP_ITEM the world default cancel Actor.victim Event.block Event.blockLocation Event.item
on ENTITY_ITEM_MERGE one player of the world (empty or the last spawned entity if no player is there) cancel Actor.entity Actor.victim Event.item
on ENTITY_ITEM_DESPAWN the world default (not the item) cancel Event.item
on ENTITY_EXPERIENCE_ORB_MERGE the orb that stays (absorbs the other) cancel
on ENTITY_WITCH_THROW_POTION the witch cancel Event.item
on ENTITY_WITCH_CONSUME_POTION the witch cancel Event.item
on ENTITY_VILLAGER_ACQUIRE_TRADE the villager (or wandering trader) cancel
on ENTITY_VILLAGER_REPLENISH_TRADE the villager
on ENTITY_UNLEASH the entity that is let off the lead Event.unleashReason
on ENTITY_ENDER_MAN_ESCAPE the enderman cancel Event.endermanEscapeReason
on ENTITY_SHEEP_REGROW_WOOL the sheep cancel
on ENTITY_SHEEP_DYE_WOOL the sheep cancel
on ENTITY_FIREWORK_EXPLODE the firework rocket cancel
on ENTITY_EXPLOSION_PRIME the world default (NOT the exploding entity) cancel

Игровые значения
Current.health → NUMBER
Current.maxHealth → NUMBER
Current.lastDamageCause → TEXT
Current.foodLevel → NUMBER
Current.saturationLevel → NUMBER
Current.exhaustionValue → NUMBER
Current.xpLevel → NUMBER
Current.xp → NUMBER
Current.armorPoints → NUMBER
Current.fireTicks → NUMBER
Current.airRemaining → NUMBER
Current.airMaximumValue → NUMBER
Current.heldSlot → NUMBER
Current.ping → NUMBER  # player
Current.velocity → VECTOR
Current.name → TEXT
Current.uuid → TEXT
Current.entityType → TEXT
Current.inventoryTitle → TEXT  # player
Current.inventoryType → TEXT  # player
Current.inventorySlots → NUMBER
Current.localeOfPlayer → TEXT  # player
Current.languageOfPlayer → TEXT  # player
Current.protocolVersion → NUMBER
Current.versionOfPlayer → TEXT  # player
Current.hitboxWidth → NUMBER  # player
Current.hitboxHeight → NUMBER
Current.hitboxLength → NUMBER
Current.fallDistance → NUMBER
Current.targetOfEntity → TEXT
Current.uuidOfShooter → TEXT
Current.gamemode → TEXT  # player
Current.directionOfProjectile → VECTOR
Current.spectatorTarget → TEXT  # player
Current.resourcePackStatus → TEXT  # player
Current.itemFrameRotation → NUMBER
Event.damage → NUMBER
Event.finalDamage → NUMBER
Event.clickedSlot → NUMBER
Event.newSlot → NUMBER
Event.oldSlot → NUMBER
Event.chatMessage → TEXT
Event.blockLocation → LOCATION
Event.oldLocation → LOCATION
Event.newLocation → LOCATION
Event.clickedItem → ITEM
Event.block → ITEM
Event.blockFace → TEXT
Event.fishingState → TEXT
Event.fishingCaught → ITEM
Event.damageReason → TEXT
Event.itemDamage → NUMBER
Event.item → ITEM
Event.interactAction → TEXT
Event.inventoryClickType → TEXT
Event.cursorItem → ITEM
Event.inventoryAction → TEXT
Event.velocity → VECTOR
Event.clickedInventoryType → TEXT
Event.slotType → TEXT
Event.regainHealthAmount → NUMBER
Event.regainHealthReason → TEXT
Event.expAmount → NUMBER
Event.oldExperienceLevel → NUMBER
Event.newExperienceLevel → NUMBER
Event.acceleration → VECTOR
Event.closeInventoryReason → TEXT
Event.hangingBreakReason → TEXT
Event.inventoryDragType → TEXT
Event.treeType → TEXT
Event.fatherUuid → TEXT
Event.motherUuid → TEXT
Event.entitySpawnReason → TEXT
Event.combustDuration → NUMBER
Event.endermanEscapeReason → TEXT
Event.entityTargetReason → TEXT
Event.igniteReason → TEXT
Event.cauldronWaterLevelChangeReason → TEXT
Event.cauldronWaterLevelChangeOldLevel → NUMBER
Event.cauldronWaterLevelChangeNewLevel → NUMBER
Event.armorStandEquipmentSlot → TEXT
Event.armorStandItem → ITEM
Event.unleashReason → TEXT
Event.furnaceSourceItem → ITEM
Event.furnaceResultItem → ITEM
Event.furnaceBurnTime → NUMBER
Event.brewingStandFuelPower → NUMBER
Event.resourcePackStatus → TEXT
Event.creativeCoinTransactionAmount → NUMBER
Event.creativeCoinTransactionName → TEXT
Event.creativeCoinTransactionDisplayName → TEXT
Event.pointsPurchaseAmount → NUMBER
Current.location → LOCATION
Current.eyeLocation → LOCATION
Current.eyeView → VECTOR
Current.playerFacingValue → TEXT
Current.targetBlockLocation → LOCATION
Current.targetBlockFace → TEXT
Current.bodyRotation → NUMBER
Current.centerOfHitbox → LOCATION
Current.blockAbove → LOCATION  # player
Current.blockUnder → LOCATION
Current.compassTarget → LOCATION  # player
Current.mainHand → ITEM
Current.offHand → ITEM
Current.helmet → ITEM
Current.chestplate → ITEM
Current.leggings → ITEM
Current.boots → ITEM
Current.entityAsItem → ITEM
Current.itemFrameItem → ITEM
World.online → NUMBER
World.likes → NUMBER
World.uniqueJoins → NUMBER
World.variablesCount → NUMBER
World.points → NUMBER
World.time → NUMBER
World.weatherDuration → NUMBER
Time.unixTime → NUMBER
Time.timestamp → TEXT
World.blocksLimitRemain → NUMBER
World.actionCounter → NUMBER
World.id → NUMBER

Операции и методы

Blocks.break(at: LOCATION ×36, tool?: ITEM)  # ...at named=tool
Blocks.copy(pos1: LOCATION, pos2: LOCATION, from: LOCATION, paste: LOCATION)
Blocks.fill(region?: REGION, block?: BLOCK, pos1: LOCATION, pos2?: LOCATION, data?: NUMBER)  # first named=pos1
Blocks.generateTree(location: LOCATION, type?: TreeType)  # named=type
Blocks.getBlockFace(location: LOCATION) → TEXT
Blocks.getBlockName(location: LOCATION) → TEXT
if Blocks.matches(at?: LOCATION, blocks?: ITEM ×36, ignoreVariant?: boolean)  # all empty=true ...blocks named=ignoreVariant
Blocks.set(at: LOCATION ×36, block?: BLOCK, preferredBlock?: ITEM, data?: NUMBER)  # first named=preferredBlock
Blocks.setBlockFace(location: LOCATION, text: TEXT)
Blocks.setBlockName(text: TEXT, locations?: LOCATION ×36)  # ...locations

Bossbar.create(name: TEXT, title?: TEXT, color?: BossbarColor, style?: BossbarStyle)  # named=color
Bossbar.hide(name: TEXT)
Bossbar.remove(name?: TEXT)
Bossbar.setColor(name?: TEXT, color?: BossbarColor)  # named=color
Bossbar.setProgress(name?: TEXT, progress: NUMBER)
Bossbar.setStyle(name?: TEXT, style?: BossbarStyle)  # named=style
Bossbar.setTitle(name?: TEXT, title?: TEXT)
Bossbar.show(name: TEXT)

Brewing.getBrewingTime(location: LOCATION) → NUMBER
Brewing.getFuelLevel(location: LOCATION) → NUMBER
Brewing.setBrewingTime(location: LOCATION, time?: NUMBER)
Brewing.setFuelLevel(location: LOCATION, level?: NUMBER)

Code.callDynamic(name?: TEXT, nextTick?: boolean)  # named=nextTick

Component.combine(components?: COMPONENT ×27, separator?: Separator) → COMPONENT  # ...components named=separator
Component.withClick(component: COMPONENT, text: TEXT, action?: ClickAction) → COMPONENT  # named=action maySkip
Component.withHover(component: COMPONENT, text: TEXT) → COMPONENT

Container.addItems(location: LOCATION, items?: ITEM ×36)  # ...items
Container.clear(locations?: LOCATION ×18)  # ...locations
Container.get(location: LOCATION, slot: NUMBER) → ITEM  # miss=AIR maySkip
if Container.hasItems(location?: LOCATION, items?: ITEM ×36, match?: Match)  # all empty=true ...items named=match
Container.itemsAt(at: LOCATION) → list<item>  # maySkip
Container.removeItems(location: LOCATION, items?: ITEM ×36)  # ...items
Container.set(location: LOCATION, slot: NUMBER ×36, item?: ITEM, preferredItem?: ITEM)  # named=preferredItem
Container.setLock(location: LOCATION, key?: TEXT)
Container.setLootTable(location: LOCATION, key?: TEXT, seed?: NUMBER)

Dict.copy(inputDict?: MAP) → MAP  # fold maySkip
Dict.debugText(dict?: MAP) → TEXT
Dict.fromEntries(keys?: TEXT ×9, values?: ANY ×9) → MAP  # fold named=keys
Dict.fromLists(keysList?: LIST, valuesList?: LIST) → MAP  # fold
Dict.get(dict?: MAP, key?: TEXT) → ANY  # fold miss=0
if Dict.hasKey(dict?: MAP, key?: TEXT)  # any empty=false
Dict.keyAt(dict?: MAP, index?: NUMBER) → ANY  # fold miss=0
Dict.keys(dict?: MAP) → list<text>  # fold
Dict.keysByValue(dict?: MAP, value: ANY) → list<text>  # fold maySkip
Dict.merge(mainDict?: MAP [изменяется], mergedDict?: MAP)
Dict.put(dict?: MAP [изменяется], key: TEXT, value: ANY)
Dict.remove(dict?: MAP [изменяется], key?: TEXT)
Dict.size(dict?: MAP) → NUMBER  # fold miss=0
Dict.sorted(inputDict?: MAP, by?: DictOrder, order?: SortOrder) → MAP  # fold named=by maySkip
Dict.valueAt(dict?: MAP, index?: NUMBER) → ANY  # fold miss=0
Dict.values(dict?: MAP) → LIST  # fold

Display.interpolate(duration?: NUMBER, delay?: NUMBER)
Display.resetBackgroundColor()
Display.resetBrightness()
Display.resetGlowColor()
Display.rotateOnAxis(axis?: VECTOR, angle?: NUMBER, mode?: RotationMode, unit?: AngleUnit, side?: RotationSide)  # named=mode
Display.setBackgroundColor(color?: TEXT, opacity?: NUMBER)
Display.setBillboard(mode?: Billboard)
Display.setBlock(block?: BLOCK)
Display.setBrightness(blockLight?: NUMBER, skyLight?: NUMBER)
Display.setDirectionRotation(direction?: VECTOR, up?: VECTOR, side?: RotationSide)  # named=side
Display.setEulerRotation(yaw?: NUMBER, pitch?: NUMBER, roll?: NUMBER, mode?: RotationMode, unit?: AngleUnit, side?: RotationSide)  # named=mode
Display.setGlowColor(color?: TEXT)
Display.setItem(item?: ITEM)
Display.setItemTransform(transform?: ItemTransform)
Display.setLineWidth(width?: NUMBER)
Display.setScale(scale?: VECTOR, mode?: UpdateMode)  # named=mode
Display.setSeeThrough(seeThrough?: boolean)  # seeThrough=true*|false
Display.setShadow(radius?: NUMBER, opacity?: NUMBER)
Display.setTeleportDuration(duration?: NUMBER)
Display.setText(texts?: TEXT ×27, separator?: Separator)  # ...texts named=separator
Display.setTextAlignment(alignment?: TextAlignment)
Display.setTextOpacity(opacity?: NUMBER)
Display.setTextShadow(shadow?: boolean)  # shadow=true*|false
Display.setTransformationMatrix(matrix?: NUMBER ×16)  # ...matrix
Display.setTranslation(translation?: VECTOR, mode?: UpdateMode)  # named=mode
Display.setViewRange(range?: NUMBER)
Display.setViewSize(width?: NUMBER, height?: NUMBER)
Display.spawnBlock(at: LOCATION, block?: BLOCK, name?: TEXT)  # named=name
Display.spawnItem(at: LOCATION, item: ITEM, name?: TEXT)  # named=name
Display.spawnText(at: LOCATION, parts: TEXT ×27, name?: TEXT, separator?: Separator)  # ...parts named=name

Effects.apply(potions?: POTION ×18, duration?: NUMBER, amplifier?: NUMBER, ambientParticles?: boolean, replaceExisting?: boolean)  # ...potions named=duration replaceExisting=true*|false
Effects.clear()
if Effects.has(potion: POTION)  # all empty=false entity
Effects.remove(potions?: POTION ×18)  # ...potions

EnderChest.clear()
EnderChest.get(slot: NUMBER) → ITEM
EnderChest.set(slot: NUMBER ×27, item?: ITEM, preferredItem?: ITEM)  # named=preferredItem
EnderChest.setContents(items?: ITEM ×27, compact?: boolean)  # ...items named=compact

if Entity.inVehicle()  # all empty=false entity
if Entity.isMob()  # all empty=false entity
if Entity.isNear(locations?: LOCATION ×27, range?: NUMBER)  # first empty=false entity ...locations named=range
if Entity.isNpc()  # all empty=false entity
if Entity.isProjectile()  # all empty=false entity
if Entity.isType(items?: ITEM ×36)  # all empty=false entity ...items
if Entity.isValid()  # all empty=false entity
Entity.moveToLocation(location: LOCATION, speed?: NUMBER)
if Entity.nameEquals(name?: TEXT ×36, ignoreCase?: boolean, ignoreColors?: boolean)  # all empty=false entity ...name named=ignoreCase
Entity.remove()
Entity.setDamage(damage?: NUMBER)
Entity.setGlowing(glowing?: boolean)
Entity.setGravity(gravity?: boolean)  # gravity=true*|false
Entity.setInvulnerable(invulnerable?: boolean)
Entity.setName(name?: TEXT, alwaysShowName?: boolean)  # named=alwaysShowName
Entity.setSilent(silent?: boolean)
Entity.setSize(size?: NUMBER)
Entity.setTarget(name?: TEXT)
if Entity.standingOnBlock(blocks?: ITEM ×18, locations?: LOCATION ×18, ignoreVariant?: boolean)  # all empty=false entity named=blocks
Entity.stopMovingToLocation()

if Event.blockMatches(blocks?: ITEM ×18, locations?: LOCATION ×18, ignoreVariant?: boolean)  # all empty=true named=blocks
Event.cancel()  # once event
if Event.chatMessageEquals(messages?: TEXT ×36, ignoreCase?: boolean)  # all empty=true ...messages named=ignoreCase
if Event.clickedSlotIn(slots?: NUMBER ×27, dragMatch?: Match)  # all empty=true ...slots named=dragMatch
if Event.interactionIs(action?: Interaction)  # first empty=false
if Event.inventoryClickButton(button?: MouseButton)  # first empty=true
if Event.itemMatches(items?: ITEM ×27, ignoreAmount?: boolean, ignoreDurability?: boolean, ignoreName?: boolean, ignoreLore?: boolean, ignoreMetadata?: boolean, ignoreEnchantments?: boolean, ignoreMaterial?: boolean, ignoreFlags?: boolean)  # first empty=false ...items named=ignoreAmount
Event.restore()  # once event
Event.setDamage(damage?: NUMBER)  # event
Event.setItem(item: ITEM)  # event
if Event.usedHand(hand?: Hand)  # first empty=false

Furnace.getBurnTime(location: LOCATION) → NUMBER
Furnace.getCookTime(location: LOCATION) → NUMBER
Furnace.setBurnTime(location: LOCATION, time?: NUMBER)
Furnace.setCookTime(location: LOCATION, time?: NUMBER)

Hologram.create(loc: LOCATION, name: TEXT, texts?: TEXT ×27)  # ...texts
Hologram.remove(names?: TEXT ×18)  # ...names

Inventory.clear()
Inventory.get(slot?: NUMBER) → ITEM  # first miss=AIR maySkip
if Inventory.isFull()  # first empty=false
Inventory.restoreSnapshot()
Inventory.saveSnapshot()
Inventory.set(slot: NUMBER ×27, item?: ITEM, preferredItem?: ANY)  # named=preferredItem
Inventory.setContents(hotbar?: ITEM ×9, main?: ITEM ×27, emptySlots?: EmptySlots)  # named=hotbar

Item.addEnchantment(item: ITEM, enchant: TEXT, level?: NUMBER) → ITEM  # maySkip
Item.appendLore(item: ITEM, lore?: TEXT) → ITEM  # fold maySkip
Item.color(item: ITEM) → TEXT  # maySkip
Item.copy(item?: ITEM) → ITEM
Item.getBookPage(book: ITEM, page?: NUMBER) → TEXT  # maySkip
Item.getProperty(item: ITEM, property?: ItemProperty) → ANY  # fold named=property maySkip
Item.getTag(item: ITEM, key?: TEXT, path?: TEXT, default?: ANY) → ANY  # maySkip
if Item.hasEnchantment(item?: ITEM, enchantment?: TEXT, level?: NUMBER)  # any empty=false
if Item.hasTag(item?: ITEM, key?: TEXT, value?: TEXT, path?: TEXT, type?: TagType)  # any empty=false named=type
if Item.isBlock(item?: ITEM)  # first empty=true
if Item.isSolid(item?: ITEM)  # first empty=true
Item.lore(item: ITEM) → list<text>  # fold maySkip
if Item.matches(item?: ITEM, items?: ITEM ×18, ignoreAmount?: boolean, ignoreDurability?: boolean, ignoreName?: boolean, ignoreLore?: boolean, ignoreMetadata?: boolean, ignoreEnchantments?: boolean, ignoreMaterial?: boolean, ignoreFlags?: boolean)  # first empty=false ...items named=ignoreAmount
Item.material(item?: ITEM) → TEXT  # fold miss=AIR
Item.playerHead(text: TEXT, source?: HeadSource) → ITEM  # named=source maySkip
Item.removeEnchantment(item: ITEM, enchant: TEXT) → ITEM  # maySkip
Item.removeLoreLine(item: ITEM, index?: NUMBER) → ITEM  # fold maySkip
Item.withAmount(item: ITEM, amount?: NUMBER) → ITEM  # fold maySkip
Item.withBookPage(book: ITEM, text?: TEXT, page?: NUMBER) → ITEM  # maySkip
Item.withColor(item: ITEM, color: TEXT) → ITEM  # maySkip
Item.withDurability(item: ITEM, durability?: NUMBER) → ITEM  # maySkip
Item.withFlags(item: ITEM, enchantments?: ItemFlag, attributes?: ItemFlag, unbreakable?: ItemFlag, potionEffects?: ItemFlag, destroys?: ItemFlag, placedOn?: ItemFlag) → ITEM  # named=enchantments maySkip
Item.withLoreLine(item: ITEM, lore?: TEXT, line?: NUMBER) → ITEM  # fold maySkip
Item.withName(item: ITEM, name?: TEXT) → ITEM  # fold maySkip
Item.withTag(item: ITEM, key: TEXT, value: ANY, path?: TEXT, type?: TagType) → ITEM  # named=type maySkip
Item.withType(item?: ITEM, material: TEXT) → ITEM  # maySkip
Item.withUnbreakable(item: ITEM, unbreakable?: boolean) → ITEM  # named=unbreakable unbreakable=true*|false maySkip
Item.withoutTag(item: ITEM, key: TEXT, path?: TEXT) → ITEM  # maySkip

Jukebox.getDisc(location: LOCATION) → ITEM
Jukebox.setDisc(location: LOCATION, item?: ITEM)

List.append(list?: LIST [изменяется], values?: ANY ×27)  # ...values
List.concat(mainList?: LIST [изменяется], appendedList?: LIST)
if List.contains(list?: LIST, value?: ANY)  # any empty=false
List.copy(inputList?: LIST) → LIST  # fold maySkip
List.debugText(list?: LIST) → TEXT
List.distinct(list?: LIST [изменяется])
if List.elementEquals(list?: LIST, index?: NUMBER, values?: ANY ×27)  # any empty=false ...values
List.fromValues(values?: ANY ×27) → LIST  # fold ...values
List.get(list?: LIST, index?: NUMBER) → ANY  # fold miss=0
List.indexOf(list?: LIST, value: ANY, last?: boolean) → NUMBER  # fold named=last maySkip
List.insert(list?: LIST [изменяется], index?: NUMBER, value: ANY)  # literal=value
if List.isEmpty(list?: LIST)  # any empty=false
List.keepOrRemoveRange(list?: LIST [изменяется], fromIndex?: NUMBER, toIndex?: NUMBER, mode?: ListRange)  # named=mode
List.random(list?: LIST) → ANY  # maySkip
List.remove(list?: LIST [изменяется], value: ANY, match?: RemoveMatch)  # named=match
List.removeAt(list?: LIST [изменяется], index?: NUMBER)
List.replace(list?: LIST [изменяется], index?: NUMBER, value: ANY)  # literal=value
List.reverse(list?: LIST [изменяется])
List.shuffle(list?: LIST [изменяется])
List.size(list?: LIST) → NUMBER  # fold miss=0
List.sorted(inputList?: LIST, order?: SortOrder) → LIST  # fold named=order maySkip

Location.blockItem(location: LOCATION) → ITEM  # maySkip
Location.centerBetween(location: LOCATION, location2: LOCATION) → LOCATION  # fold
Location.coordinate(location?: LOCATION, axis?: LocationAxis) → NUMBER  # fold named=axis maySkip
Location.direction(location: LOCATION) → VECTOR
Location.distance(from: LOCATION, to: LOCATION) → NUMBER  # fold
if Location.inRegion(locInRange?: LOCATION, loc1?: LOCATION, loc2?: LOCATION)  # any empty=false
Location.lookAt(location: LOCATION, location2: LOCATION) → LOCATION  # maySkip
Location.randomBetween(location: LOCATION, location2: LOCATION, keepDecimals?: boolean) → LOCATION  # named=keepDecimals
Location.rayTrace(start: LOCATION, width?: NUMBER, length?: NUMBER, entities?: LIST, blocks?: BLOCK ×18, collision?: RayCollision, ignorePassable?: boolean, ignoreFluids?: boolean) → { block?: LOCATION, face?: TEXT, uuid?: TEXT, hit?: LOCATION }  # ...blocks named=collision maySkip
if Location.regionContains(loc1?: LOCATION, loc2?: LOCATION, loc3?: LOCATION, loc4?: LOCATION, mode?: RegionMatch)  # first empty=false named=mode
Location.rounded(location: LOCATION, keepRotation?: boolean, axes?: RoundAxes, to?: BlockPoint) → LOCATION  # fold named=keepRotation keepRotation=true*|false
Location.unpack(location: LOCATION) → { x?: NUMBER, y?: NUMBER, z?: NUMBER, yaw?: NUMBER, pitch?: NUMBER }
Location.withCoordinates(location?: LOCATION, yaw?: NUMBER, pitch?: NUMBER, x?: NUMBER, y?: NUMBER, z?: NUMBER, yawMode?: UpdateMode, pitchMode?: UpdateMode, xMode?: UpdateMode, yMode?: UpdateMode, zMode?: UpdateMode) → LOCATION  # fold named=yawMode maySkip
Location.withDirection(location: LOCATION, vector: VECTOR) → LOCATION  # maySkip

Menu.addRow(items?: ITEM ×9, edge?: MenuEdge)  # ...items named=edge
Menu.close()
if Menu.cursorItemMatches(items?: ITEM ×27, ignoreAmount?: boolean, ignoreDurability?: boolean, ignoreName?: boolean, ignoreLore?: boolean, ignoreMetadata?: boolean, ignoreEnchantments?: boolean, ignoreMaterial?: boolean, ignoreFlags?: boolean)  # first empty=false ...items named=ignoreAmount
Menu.expand(rows?: NUMBER, items?: ITEM ×27)  # ...items
Menu.get(slot?: NUMBER) → ITEM  # miss=AIR maySkip
Menu.open(title?: TEXT, items?: ITEM ×27, type?: MenuType)  # ...items named=type
Menu.openBlock(location: LOCATION, copy?: boolean)  # named=copy
Menu.openEntity(location: LOCATION, radius?: NUMBER, copy?: boolean)  # named=copy
Menu.removeRows(number?: NUMBER, edge?: MenuEdge)  # named=edge
Menu.set(slot: NUMBER ×27, item?: ITEM)
Menu.setCursorItem(item?: ITEM)
Menu.setTitle(name?: TEXT)
if Menu.titleEquals(texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)  # any empty=false ...texts named=ignoreCase

NoteBlock.playNote(location: LOCATION, instrument: TEXT)
NoteBlock.setNote(location: LOCATION, octave?: NUMBER, note?: Note, accidental?: Accidental)  # named=note

Number.abs(num?: NUMBER) → NUMBER  # fold
Number.acos(num?: NUMBER) → NUMBER  # maySkip
Number.asin(num?: NUMBER) → NUMBER  # maySkip
Number.atan(num?: NUMBER) → NUMBER
Number.cos(num?: NUMBER) → NUMBER
Number.decrement(variable: VARIABLE [изменяется], number?: NUMBER)
Number.degrees(num?: NUMBER) → NUMBER  # maySkip
Number.difference(number?: NUMBER, numbers?: NUMBER ×27) → NUMBER  # fold ...numbers
Number.exp(num?: NUMBER) → NUMBER  # maySkip
Number.increment(variable: VARIABLE [изменяется], number?: NUMBER)
Number.log(num?: NUMBER) → NUMBER  # maySkip
Number.logBase(argument?: NUMBER, base?: NUMBER) → NUMBER  # maySkip
Number.max(num1?: NUMBER, num2?: NUMBER) → NUMBER  # fold
Number.min(num1?: NUMBER, num2?: NUMBER) → NUMBER  # fold
Number.perlinNoise(location: LOCATION, seed?: NUMBER, frequency?: NUMBER, octaves?: NUMBER, lacunarity?: NUMBER, persistence?: NUMBER, normalized?: boolean) → NUMBER  # named=normalized normalized=true*|false
Number.pow(num?: NUMBER, degree?: NUMBER) → NUMBER  # fold maySkip
Number.product(number?: NUMBER, numbers: NUMBER ×27) → NUMBER  # fold ...numbers maySkip
Number.quotient(number?: NUMBER, numbers?: NUMBER ×27) → NUMBER  # fold ...numbers
Number.radians(num?: NUMBER) → NUMBER
Number.randomInt(min?: NUMBER, max?: NUMBER) → NUMBER
Number.remainder(dividend?: NUMBER, divisor?: NUMBER) → NUMBER  # fold
Number.round(number?: NUMBER, scale?: NUMBER, mode?: Rounding) → NUMBER  # fold named=mode
Number.simplexNoise(location: LOCATION, seed?: NUMBER, frequency?: NUMBER, octaves?: NUMBER, lacunarity?: NUMBER, persistence?: NUMBER, normalized?: boolean) → NUMBER  # named=normalized normalized=true*|false maySkip
Number.sin(num?: NUMBER) → NUMBER
Number.sqrt(num?: NUMBER) → NUMBER  # fold maySkip
Number.sum(numbers?: NUMBER ×27, number?: NUMBER) → NUMBER  # fold ...numbers named=number
Number.tan(num?: NUMBER) → NUMBER
Number.voronoiNoise(location: LOCATION, noiseKey?: NUMBER, noiseFrequency?: NUMBER, displacement?: NUMBER, cellValueOnly?: boolean) → NUMBER  # named=cellValueOnly

Particles.circle(particle: PARTICLE, location: LOCATION, vector: VECTOR, radius?: NUMBER, amount?: NUMBER, angle?: NUMBER, unit?: AngleUnit)  # named=unit
Particles.cube(particle: PARTICLE, firstCorner: LOCATION, secondCorner: LOCATION, step?: NUMBER, shape?: ParticleCube)  # named=shape
Particles.line(particle: PARTICLE, startLocation: LOCATION, endLocation: LOCATION, number?: NUMBER, spacing?: ParticleSpacing)  # named=spacing
Particles.lineNearby(particle: PARTICLE, startLocation: LOCATION, endLocation: LOCATION)
Particles.ray(particle: PARTICLE, from: LOCATION, direction: VECTOR, steps?: NUMBER, spacing?: ParticleSpacing)  # named=spacing spacing=COUNT|DISTANCE
Particles.show(particle: PARTICLE, at: LOCATION ×18, count?: NUMBER, speed?: NUMBER, x?: NUMBER, y?: NUMBER, z?: NUMBER)  # ...at named=count
Particles.showNearby(particle: PARTICLE, at: LOCATION ×18, count?: NUMBER, speed?: NUMBER, x?: NUMBER, y?: NUMBER, z?: NUMBER)  # ...at named=count
Particles.sphere(particle: PARTICLE, location: LOCATION, radius?: NUMBER, count?: NUMBER)

Player.actionBar(message: TEXT)
Player.addAir(air?: NUMBER)
Player.addExhaustion(exhaustion?: NUMBER)
Player.addFoodLevel(food?: NUMBER)
Player.addMaxHealth(hp?: NUMBER)
Player.addSaturation(saturation?: NUMBER)
Player.addXpLevels(xp?: NUMBER)
Player.addXpProgress(xp?: NUMBER)
Player.bedLeave()
if Player.blocking()  # all empty=true
Player.clearChat()
Player.damage(damage?: NUMBER)
Player.damageAnimation(style?: HurtAnimation)
Player.dialogue(messages?: TEXT ×27, delay?: NUMBER)  # ...messages named=delay
if Player.flying()  # all empty=true
Player.getItemCooldown(item: ITEM) → NUMBER
Player.giveItems(items?: ITEM ×36)  # ...items
Player.giveRandomItem(items?: ITEM ×36)  # ...items
if Player.gliding()  # all empty=true
Player.handAnimation(hand?: Hand)
if Player.hasGameMode(mode?: GameMode)  # first empty=false
if Player.hasGoldTransaction(key?: TEXT, creativecoins?: NUMBER)  # all empty=true literal=key
if Player.hasItemCooldown(item?: ITEM)  # any empty=false
if Player.hasItems(items?: ITEM ×36, match?: Match)  # all empty=true ...items named=match
if Player.hasPermission(permission?: PlotPermission)  # first empty=false
if Player.hasResourcePack()  # any empty=false
Player.heal(hp?: NUMBER)
if Player.heldSlotIn(slots?: NUMBER ×9)  # all empty=true ...slots
if Player.holding(items?: ITEM ×27, ignoreAmount?: boolean, ignoreDurability?: boolean, ignoreName?: boolean, ignoreLore?: boolean, hand?: Hand, ignoreMetadata?: boolean, ignoreEnchantments?: boolean, ignoreMaterial?: boolean, ignoreFlags?: boolean)  # first empty=false ...items named=ignoreAmount hand=ANY*|MAIN|OFF|BOTH
if Player.isInWater()  # all empty=true
Player.kick()
Player.launchForward(multiplier?: NUMBER)
Player.launchToward(location: LOCATION)
Player.launchUp(multiplier?: NUMBER)
Player.lay(location: LOCATION, onlySelf?: boolean)  # named=onlySelf
Player.lookAt(location: LOCATION)
if Player.lookingAt(blocks?: ITEM ×9, locations?: LOCATION ×9, distance?: NUMBER, ignoreVariant?: boolean)  # all empty=true named=blocks
Player.message(parts?: TEXT ×27, separator?: Separator)  # ...parts named=separator
Player.messageComponents(components?: COMPONENT ×27, separator?: Separator)  # ...components named=separator
Player.moveToPlot(id: TEXT)
if Player.nameEquals(name?: TEXT ×36, ignoreCase?: boolean)  # all empty=true ...name named=ignoreCase
if Player.near(locations?: LOCATION ×27, range?: NUMBER)  # first empty=true ...locations named=range
Player.openBook(texts?: TEXT ×27)  # ...texts
Player.openLinkBook(link?: TEXT)
Player.randomTeleport(locations: LOCATION ×36, mode?: TeleportMode)  # ...locations named=mode
Player.removeItems(items?: ITEM ×36)  # ...items
Player.rideEntity(name: TEXT)
Player.setAirMaximum(air?: NUMBER)
Player.setAirRemaining(air?: NUMBER)
Player.setArmor(helmet?: ITEM, chestplate?: ITEM, leggings?: ITEM, boots?: ITEM, emptySlots?: EmptySlots)  # named=helmet
Player.setCompassTarget(location: LOCATION)
Player.setDropItemsOnDeath(enabled?: boolean)
Player.setExhaustion(exhaustion?: NUMBER)
Player.setFlightSpeed(speed?: NUMBER)
Player.setFoodLevel(food?: NUMBER)
Player.setGameMode(mode?: GameMode)
Player.setHand(item?: ITEM, hand?: Hand)
Player.setHealth(hp?: NUMBER)
Player.setHeldSlot(slot?: NUMBER)
Player.setItemCooldown(item: ITEM, ticks?: NUMBER)
Player.setMaxHealth(hp?: NUMBER)
Player.setOnFire(ticks?: NUMBER)
Player.setResourcePack(link?: TEXT)
Player.setSaturationLevel(saturation?: NUMBER)
Player.setVelocity(x?: NUMBER, y?: NUMBER, z?: NUMBER)
Player.setVisible(visible?: boolean)
Player.setWalkSpeed(speed?: NUMBER)
Player.setXpLevel(xp?: NUMBER)
Player.setXpProgress(xp?: NUMBER)
Player.showSneaking(enabled?: boolean)  # enabled=true*|false
if Player.sneaking()  # all empty=true
if Player.sprinting()  # all empty=true
if Player.standingOn(blocks?: ITEM ×18, locations?: LOCATION ×18, ignoreVariant?: boolean)  # all empty=true named=blocks
Player.startFlying()
Player.stopFlying(allowRestart?: boolean)  # named=allowRestart
Player.teleport(location: LOCATION, mode?: TeleportMode)  # named=mode
Player.teleportSequence(locations: LOCATION ×27, delay?: NUMBER, mode?: TeleportMode)  # ...locations named=delay
Player.title(title?: TEXT, subtitle?: TEXT, duration?: NUMBER, fadein?: NUMBER, fadeout?: NUMBER)
Player.tryGoldTransaction(name?: TEXT, displayName?: TEXT, creativecoins?: NUMBER, remember?: boolean)  # named=remember remember=true*|false
if Player.voted()  # all empty=true
if Player.wearing(items?: ITEM ×27, ignoreAmount?: boolean, ignoreDurability?: boolean, ignoreName?: boolean, ignoreLore?: boolean, ignoreMetadata?: boolean, ignoreEnchantments?: boolean, ignoreMaterial?: boolean, ignoreFlags?: boolean)  # first empty=true ...items named=ignoreAmount

Scoreboard.create(name: TEXT, displayName?: TEXT)
Scoreboard.hide()
Scoreboard.remove(name?: TEXT)
Scoreboard.removeScore(name?: TEXT, tag?: TEXT, score?: NUMBER)
Scoreboard.setDisplayName(name: TEXT, displayName: TEXT)
Scoreboard.setScore(name?: TEXT, tag: TEXT, score?: NUMBER)
Scoreboard.show(name: TEXT)

Select.addAllEntities()
Select.addAllMobs()
Select.addAllPlayers()
Select.addEntitiesWhere(condition: CONDITION)
Select.addLastSpawnedEntity()
Select.addLastSpawnedMob()
Select.addMobsWhere(condition: CONDITION)
Select.addPlayersWhere(condition: CONDITION)
Select.addRandomEntity()
Select.addRandomMob()
Select.addRandomPlayer()
Select.allEntities()
Select.allMobs(condition?: CONDITION)
Select.allPlayers()
Select.byUuid(texts?: TEXT ×27)  # ...texts
Select.countEntitiesWhere(condition: CONDITION) → NUMBER
Select.countMobsWhere(condition: CONDITION) → NUMBER
Select.countPlayersWhere(condition: CONDITION) → NUMBER
Select.defaultEntity()
Select.defaultPlayer()
Select.entitiesWhere(condition: CONDITION)
Select.filter(condition: CONDITION)
Select.filterByDistance(center?: LOCATION, radius?: NUMBER, limit?: NUMBER, ignoreY?: boolean, order?: DistanceOrder)  # named=ignoreY
Select.filterByRay(start?: LOCATION, length?: NUMBER, width?: NUMBER, limit?: NUMBER, stopAtBlocks?: boolean, ignorePassable?: boolean, ignoreFluids?: boolean) → LOCATION  # named=width stopAtBlocks=true*|false maySkip
Select.filterRandomly(count?: NUMBER)
Select.fromEvent(role?: EventRole)
Select.invert(targets?: SelectionKind)
Select.lastSpawnedEntity()
Select.lastSpawnedMob()
Select.mobsWhere(condition: CONDITION)
Select.playersWhere(condition: CONDITION)
Select.randomEntity()
Select.randomMob()
Select.randomPlayer()

Set.add(set?: SET [изменяется], values?: ANY ×27)  # ...values
if Set.contains(set?: SET, value?: ANY)  # any empty=false
Set.copy(inputSet?: SET) → SET  # fold maySkip
Set.debugText(set?: SET) → TEXT
Set.difference(mainSet?: SET [изменяется], otherSet?: SET)
Set.fromValues(values?: ANY ×27) → SET  # fold ...values
Set.intersect(mainSet?: SET [изменяется], otherSet?: SET)
Set.remove(set?: SET [изменяется], values?: ANY ×27)  # ...values
Set.size(set?: SET) → NUMBER  # fold miss=0
Set.toList(set?: SET) → LIST  # fold
Set.union(mainSet?: SET [изменяется], otherSet?: SET)

Sign.getLine(location: LOCATION, number: NUMBER) → TEXT  # maySkip
if Sign.hasText(location?: LOCATION, text?: TEXT, line?: NUMBER, ignoreCase?: boolean, ignoreColors?: boolean)  # all empty=true named=ignoreCase
Sign.setLine(location: LOCATION, text: TEXT, line?: NUMBER)

Sound.play(sound: TEXT, volume?: NUMBER, pitch?: NUMBER, location?: LOCATION, category?: SoundCategory)  # named=category
Sound.stop(sounds?: TEXT ×27)  # ...sounds

Spawner.getEntityType(location: LOCATION) → TEXT
Spawner.getParameter(location: LOCATION, parameter?: SpawnerParameter) → NUMBER  # named=parameter maySkip
Spawner.setEntityType(location: LOCATION, name: TEXT)
Spawner.setParameter(location: LOCATION, number?: NUMBER, parameter?: SpawnerParameter)  # named=parameter

Text.changeCase(text: TEXT, case?: TextCase) → TEXT  # fold named=case
Text.charAt(text: TEXT, index?: NUMBER) → TEXT  # fold maySkip
Text.charCode(text: TEXT) → NUMBER  # fold maySkip
if Text.contains(text?: TEXT, texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)  # any empty=false ...texts named=ignoreCase
if Text.endsWith(text?: TEXT, texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)  # any empty=false ...texts named=ignoreCase
if Text.equals(text?: TEXT, texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)  # any empty=false ...texts named=ignoreCase
Text.fromCharCode(number?: NUMBER) → TEXT  # fold maySkip
Text.hexFromHsb(hue?: NUMBER, sat?: NUMBER, bright?: NUMBER) → TEXT
Text.hexFromHsl(hue?: NUMBER, sat?: NUMBER, light?: NUMBER) → TEXT
Text.hexFromRgb(red?: NUMBER, green?: NUMBER, blue?: NUMBER) → TEXT  # fold
Text.indexOf(text: TEXT, search: TEXT, from?: NUMBER, last?: boolean) → NUMBER  # fold named=last
Text.join(texts?: TEXT ×27, separator?: Separator) → TEXT  # fold ...texts named=separator
Text.length(text: TEXT) → NUMBER  # fold
if Text.matchesRegex(regex?: TEXT, texts?: TEXT ×27, ignoreCase?: boolean, match?: Match, ignoreColors?: boolean)  # any empty=false ...texts named=ignoreCase
Text.parseNumber(text: TEXT) → NUMBER  # fold maySkip
Text.regexGroup(text: TEXT, regex: TEXT, group?: NUMBER) → TEXT  # maySkip
Text.repeat(text: TEXT, count?: NUMBER) → TEXT  # fold maySkip
Text.replace(text: TEXT, search?: TEXT, replacement?: TEXT, ignoreCase?: boolean, ignoreColors?: boolean) → TEXT  # fold named=ignoreCase
Text.replaceRegex(text: TEXT, regex: TEXT, replace: TEXT, firstOnly?: boolean, ignoreCase?: boolean, multiline?: boolean, literal?: boolean, unixLines?: boolean, comments?: boolean, dotAll?: boolean, canonicalEquivalence?: boolean) → TEXT  # named=firstOnly maySkip
Text.slice(text: TEXT, start?: NUMBER, end?: NUMBER, mode?: TextRange) → TEXT  # fold named=mode maySkip
Text.split(text: TEXT, separator?: TEXT) → list<text>  # fold
if Text.startsWith(text?: TEXT, texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)  # any empty=false ...texts named=ignoreCase
Text.stripColors(text: TEXT) → TEXT  # fold

Time.formatTimestamp(milliseconds?: NUMBER, pattern?: TEXT, language?: TEXT, format?: TimestampFormat) → TEXT  # named=pattern maySkip
Time.getTimestamp() → TEXT
Time.getUnixTime() → NUMBER

Transfer.read(channelName?: TEXT) → ANY  # literal=channelName maySkip
Transfer.send(to?: NUMBER, channel?: TEXT, values?: ANY ×27)  # ...values literal=channel
Transfer.sendList(to?: NUMBER, channel?: TEXT, list?: LIST)  # literal=channel

if Var.between(number?: NUMBER, num1?: NUMBER, num2?: NUMBER, includeLower?: boolean, includeUpper?: boolean)  # first empty=false named=includeLower
if Var.compareNumber(num1?: NUMBER, num2?: NUMBER, operator?: Comparison)  # first empty=false named=operator
if Var.equals(obj?: ANY, objects?: ANY ×27)  # any empty=false ...objects literal=obj
if Var.exist(variable?: VARIABLE)  # first empty=true
Var.getVariableNames() → list<text>  # maySkip
if Var.notEquals(obj?: ANY, objects?: ANY ×27)  # all empty=true ...objects literal=obj
Var.randomValue(values?: ANY ×27) → ANY  # ...values maySkip
if Var.typeEquals(value?: ANY, state?: MARKER)  # first empty=false named=state
Var.valueOf(values?: ANY ×27, separator?: Separator) → ANY  # ...values named=separator

Vector.add(vector: VECTOR, vectors: VECTOR ×27) → VECTOR  # fold ...vectors maySkip
Vector.align(vector: VECTOR, unitLength?: boolean) → VECTOR  # fold named=unitLength
Vector.angle(vector: VECTOR, vector2: VECTOR, unit?: AngleUnit) → NUMBER  # named=unit maySkip
Vector.betweenLocations(from: LOCATION, to: LOCATION) → VECTOR  # fold
Vector.blockFace(vector: VECTOR) → TEXT  # fold
Vector.coordinate(vector: VECTOR, axis?: Axis) → NUMBER  # fold named=axis
Vector.cross(vector: VECTOR, vector2: VECTOR) → VECTOR  # fold
Vector.divide(vector: VECTOR, vector2: VECTOR) → VECTOR  # fold
Vector.dot(vector: VECTOR, vector2: VECTOR) → NUMBER  # fold
Vector.fromBlockFace(face: TEXT) → VECTOR  # fold maySkip
Vector.fromCoordinates(x?: NUMBER, y?: NUMBER, z?: NUMBER) → VECTOR  # fold
Vector.length(vector: VECTOR) → NUMBER  # fold
Vector.midpoint(vector: VECTOR, vector2: VECTOR) → VECTOR  # fold
Vector.multiply(vector: VECTOR, vector2: VECTOR) → VECTOR  # fold
Vector.reflect(vector: VECTOR, vector2: VECTOR, scale?: NUMBER) → VECTOR  # fold
Vector.rotateAround(vector: VECTOR, vector2: VECTOR, angle?: NUMBER, unit?: AngleUnit) → VECTOR  # named=unit
Vector.rotateOnAxis(vector: VECTOR, angle?: NUMBER, axis?: Axis, unit?: AngleUnit) → VECTOR  # named=axis
Vector.scale(vector: VECTOR, number?: NUMBER) → VECTOR  # fold
Vector.subtract(vector: VECTOR, vectors: VECTOR ×27) → VECTOR  # fold ...vectors maySkip
Vector.unpack(vector: VECTOR) → { x?: NUMBER, y?: NUMBER, z?: NUMBER }
Vector.withCoordinate(vector: VECTOR, value?: NUMBER, axis?: Axis) → VECTOR  # fold named=axis
Vector.withLength(vector: VECTOR, length?: NUMBER) → VECTOR  # fold

World.explode(at: LOCATION ×9, power?: NUMBER, startFire?: boolean, breakBlocks?: boolean)  # ...at named=power breakBlocks=true*|false
World.launchFirework(item?: ITEM, at: LOCATION ×12, name?: TEXT, power?: NUMBER, glowing?: boolean)  # ...at named=name
World.playFireworkExplosion(item?: ITEM, at?: LOCATION ×9)  # ...at
World.setDifficulty(difficulty?: Difficulty)  # once
World.setGameRule(rule?: GameRule, value?: TEXT)  # first
World.setPvpParams(horizontal?: NUMBER, vertical?: NUMBER, verticalLimit?: NUMBER, extraHorizontal?: NUMBER, extraVertical?: NUMBER, playerHitDelay?: NUMBER, mobHitDelay?: NUMBER, critMultiplier?: NUMBER)  # first named=horizontal
World.setTime(time?: NUMBER, unit?: WorldTimeUnit)  # first named=unit
World.spawnItem(item: ITEM, at: LOCATION ×18, name?: TEXT, delay?: NUMBER, glowing?: boolean, gravity?: boolean)  # ...at named=name gravity=true*|false
World.spawnLightning(location: LOCATION, visualOnly?: boolean)  # named=visualOnly
World.spawnMob(mob?: ITEM, at: LOCATION ×18, name?: TEXT, maxHp?: NUMBER, currentHp?: NUMBER, speed?: NUMBER, damage?: NUMBER, followRange?: NUMBER, age?: NUMBER, potions?: POTION ×9, duration?: NUMBER, amplifier?: NUMBER, helmet?: ITEM, chestplate?: ITEM, leggings?: ITEM, boots?: ITEM, helmetDrop?: NUMBER, chestplateDrop?: NUMBER, leggingsDrop?: NUMBER, bootsDrop?: NUMBER, mainHand?: ITEM, offHand?: ITEM, mainHandDrop?: NUMBER, offHandDrop?: NUMBER, silent?: boolean, glowing?: boolean, persistent?: boolean, gravity?: boolean, invulnerable?: boolean, alwaysShowName?: boolean, lockAge?: boolean, tamed?: boolean, ai?: boolean, ambientParticles?: boolean, canPickUpItems?: boolean)  # ...at named=name persistent=false|true gravity=true*|false ai=true*|false
World.spawnNpc(mob?: ITEM, at: LOCATION ×18, name?: TEXT, maxHp?: NUMBER, currentHp?: NUMBER, speed?: NUMBER, damage?: NUMBER, followRange?: NUMBER, skin?: TEXT, age?: NUMBER, potions?: POTION ×9, duration?: NUMBER, amplifier?: NUMBER, helmet?: ITEM, chestplate?: ITEM, leggings?: ITEM, boots?: ITEM, helmetDrop?: NUMBER, chestplateDrop?: NUMBER, leggingsDrop?: NUMBER, bootsDrop?: NUMBER, mainHand?: ITEM, offHand?: ITEM, mainHandDrop?: NUMBER, offHandDrop?: NUMBER, silent?: boolean, glowing?: boolean, persistent?: boolean, gravity?: boolean, invulnerable?: boolean, lockAge?: boolean, tamed?: boolean, ai?: boolean, ambientParticles?: boolean, canPickUpItems?: boolean)  # ...at named=name silent=true*|false persistent=false|true gravity=true*|false invulnerable=true*|false ai=false|true ambientParticles=true*|false
World.spawnTnt(at: LOCATION ×9, name?: TEXT, power?: NUMBER, fuse?: NUMBER, glowing?: boolean, gravity?: boolean)  # ...at named=name gravity=true*|false
World.spawnVehicle(item?: ITEM, at: LOCATION ×9, name?: TEXT, speed?: NUMBER, block?: ITEM, glowing?: boolean, gravity?: boolean, invulnerable?: boolean, slowWhenEmpty?: boolean, silent?: boolean)  # ...at named=name gravity=true*|false
World.spawnXpOrb(xp?: NUMBER, at: LOCATION ×18, name?: TEXT, gravity?: boolean)  # ...at named=name gravity=true*|false
World.weather(weather?: Weather, duration?: NUMBER, unit?: TimeUnit)  # first named=unit

if component.equals(objects?: ANY ×27)  # any empty=false ...objects
if component.exists()  # first empty=true
if component.isType(state?: MARKER)  # first empty=false
if component.notEquals(objects?: ANY ×27)  # all empty=true ...objects
component.withClick(text: TEXT, action?: ClickAction) → COMPONENT  # named=action maySkip
component.withHover(text: TEXT) → COMPONENT

dict.clear(keys?: TEXT ×9, values?: ANY ×9)  # mut ...values
dict.copy() → MAP  # fold maySkip
dict.debugText() → TEXT
dict.entryAt(index: NUMBER) → { key?: ANY, value?: ANY }  # keyAt+valueAt miss=0
if dict.equals(objects?: ANY ×27)  # any empty=false ...objects
if dict.exists()  # first empty=true
dict.fromLists(keysList?: LIST, valuesList?: LIST)  # mut
dict.get(key?: TEXT) → ANY  # fold miss=0
if dict.hasKey(key?: TEXT)  # any empty=false
if dict.isType(state?: MARKER)  # first empty=false
dict.keyAt(index?: NUMBER) → ANY  # fold miss=0
dict.keys() → list<text>  # fold
dict.keysByValue(value: ANY) → list<text>  # fold maySkip
dict.merge(mergedDict?: MAP)  # mut
if dict.notEquals(objects?: ANY ×27)  # all empty=true ...objects
dict.put(key: TEXT, value: ANY)  # mut
dict.remove(key?: TEXT)  # mut
dict.size() → NUMBER  # fold miss=0
dict.sort(by?: DictOrder, order?: SortOrder) → MAP  # mut fold named=by maySkip
dict.sorted(by?: DictOrder, order?: SortOrder) → MAP  # fold named=by maySkip
dict.valueAt(index?: NUMBER) → ANY  # fold miss=0
dict.values() → LIST  # fold

if entityType.equals(objects?: ANY ×27)  # any empty=false ...objects
if entityType.exists()  # first empty=true
if entityType.isType(state?: MARKER)  # first empty=false
if entityType.notEquals(objects?: ANY ×27)  # all empty=true ...objects

item.addEnchantment(enchant: TEXT, level?: NUMBER) → ITEM  # maySkip
item.amount() → NUMBER  # fold maySkip
item.appendLore(lore?: TEXT) → ITEM  # fold maySkip
item.bookPage(page?: NUMBER) → TEXT  # maySkip
item.color() → TEXT  # maySkip
item.damage() → NUMBER  # fold maySkip
if item.equals(objects?: ANY ×27)  # any empty=false ...objects
if item.exists()  # first empty=true
item.getProperty(property?: ItemProperty) → ANY  # fold named=property maySkip
item.getTag(key?: TEXT, path?: TEXT, default?: ANY) → ANY  # maySkip
if item.hasEnchantment(enchantment?: TEXT, level?: NUMBER)  # any empty=false
if item.hasTag(key?: TEXT, value?: TEXT, path?: TEXT, type?: TagType)  # any empty=false named=type
if item.isBlock()  # first empty=true
if item.isSolid()  # first empty=true
if item.isType(state?: MARKER)  # first empty=false
if item.itemEquals(items?: ITEM ×18, ignoreAmount?: boolean, ignoreDurability?: boolean, ignoreName?: boolean, ignoreLore?: boolean, ignoreMetadata?: boolean, ignoreEnchantments?: boolean, ignoreMaterial?: boolean, ignoreFlags?: boolean)  # first empty=false ...items named=ignoreAmount
item.lore() → list<text>  # fold maySkip
item.material() → TEXT  # fold miss=AIR
item.name() → TEXT  # fold maySkip
if item.notEquals(objects?: ANY ×27)  # all empty=true ...objects
item.removeEnchantment(enchant: TEXT) → ITEM  # maySkip
item.removeLoreLine(index?: NUMBER) → ITEM  # fold maySkip
item.withAmount(amount?: NUMBER) → ITEM  # fold maySkip
item.withBookPage(text?: TEXT, page?: NUMBER) → ITEM  # maySkip
item.withColor(color: TEXT) → ITEM  # maySkip
item.withDurability(durability?: NUMBER) → ITEM  # maySkip
item.withFlags(enchantments?: ItemFlag, attributes?: ItemFlag, unbreakable?: ItemFlag, potionEffects?: ItemFlag, destroys?: ItemFlag, placedOn?: ItemFlag) → ITEM  # named=enchantments maySkip
item.withLore(lines: LIST) → ITEM  # const
item.withLoreLine(lore?: TEXT, line?: NUMBER) → ITEM  # fold maySkip
item.withName(name?: TEXT) → ITEM  # fold maySkip
item.withTag(key: TEXT, value: ANY, path?: TEXT, type?: TagType) → ITEM  # named=type maySkip
item.withType(material: TEXT) → ITEM  # maySkip
item.withUnbreakable(unbreakable?: boolean) → ITEM  # named=unbreakable unbreakable=true*|false maySkip
item.withoutTag(key: TEXT, path?: TEXT) → ITEM  # maySkip

list.append(values?: ANY ×27)  # mut ...values
list.clear(values?: ANY ×27)  # mut ...values
list.concat(appendedList?: LIST)  # mut
if list.contains(value?: ANY)  # any empty=false
list.copy() → LIST  # fold maySkip
list.debugText() → TEXT
list.distinct()  # mut
if list.elementEquals(index?: NUMBER, values?: ANY ×27)  # any empty=false ...values
if list.equals(objects?: ANY ×27)  # any empty=false ...objects
if list.exists()  # first empty=true
list.get(index?: NUMBER) → ANY  # fold miss=0
list.indexOf(value: ANY, last?: boolean) → NUMBER  # fold named=last maySkip
list.insert(index?: NUMBER, value: ANY)  # mut literal=value
if list.isEmpty()  # any empty=false
if list.isType(state?: MARKER)  # first empty=false
if list.notEquals(objects?: ANY ×27)  # all empty=true ...objects
list.random() → ANY  # maySkip
list.remove(value: ANY, match?: RemoveMatch)  # mut named=match
list.removeAt(index?: NUMBER)  # mut
list.replace(index?: NUMBER, value: ANY)  # mut literal=value
list.reverse()  # mut
list.shuffle()  # mut
list.size() → NUMBER  # fold miss=0
list.sort(order?: SortOrder) → LIST  # mut fold named=order maySkip
list.sorted(order?: SortOrder) → LIST  # fold named=order maySkip
list.sublist(fromIndex?: NUMBER, toIndex?: NUMBER, mode?: ListRange)  # mut named=mode

location.blockItem() → ITEM  # maySkip
location.centerTo(location2: LOCATION) → LOCATION  # fold
location.coordinate(axis?: LocationAxis) → NUMBER  # fold named=axis maySkip
location.direction() → VECTOR
location.distance(to: LOCATION) → NUMBER  # fold
if location.equals(objects?: ANY ×27)  # any empty=false ...objects
if location.exists()  # first empty=true
if location.inRegion(region?: REGION, loc1?: LOCATION, loc2?: LOCATION)  # any empty=false named=loc1
if location.isType(state?: MARKER)  # first empty=false
location.lookAt(location2: LOCATION) → LOCATION  # maySkip
if location.notEquals(objects?: ANY ×27)  # all empty=true ...objects
location.offset(x?: NUMBER, y?: NUMBER, z?: NUMBER, yaw?: NUMBER, pitch?: NUMBER, yawMode?: UpdateMode, pitchMode?: UpdateMode) → LOCATION  # fold named=yaw maySkip
location.perlinNoise(seed?: NUMBER, frequency?: NUMBER, octaves?: NUMBER, lacunarity?: NUMBER, persistence?: NUMBER, normalized?: boolean) → NUMBER  # named=normalized normalized=true*|false
location.randomTo(location2: LOCATION, keepDecimals?: boolean) → LOCATION  # named=keepDecimals
location.rayTrace(width?: NUMBER, length?: NUMBER, entities?: LIST, blocks?: BLOCK ×18, collision?: RayCollision, ignorePassable?: boolean, ignoreFluids?: boolean) → { block?: LOCATION, face?: TEXT, uuid?: TEXT, hit?: LOCATION }  # ...blocks named=collision maySkip
location.rounded(keepRotation?: boolean, axes?: RoundAxes, to?: BlockPoint) → LOCATION  # fold named=keepRotation keepRotation=true*|false
location.simplexNoise(seed?: NUMBER, frequency?: NUMBER, octaves?: NUMBER, lacunarity?: NUMBER, persistence?: NUMBER, normalized?: boolean) → NUMBER  # named=normalized normalized=true*|false maySkip
location.unpack() → { x?: NUMBER, y?: NUMBER, z?: NUMBER, yaw?: NUMBER, pitch?: NUMBER }
location.vectorTo(to: LOCATION) → VECTOR  # fold
location.voronoiNoise(noiseKey?: NUMBER, noiseFrequency?: NUMBER, displacement?: NUMBER, cellValueOnly?: boolean) → NUMBER  # named=cellValueOnly
location.withCoordinates(yaw?: NUMBER, pitch?: NUMBER, x?: NUMBER, y?: NUMBER, z?: NUMBER, yawMode?: UpdateMode, pitchMode?: UpdateMode, xMode?: UpdateMode, yMode?: UpdateMode, zMode?: UpdateMode) → LOCATION  # fold named=yawMode maySkip
location.withDirection(vector: VECTOR) → LOCATION  # maySkip

number.abs() → NUMBER  # fold
number.acos() → NUMBER  # maySkip
number.add(numbers?: NUMBER ×27) → NUMBER  # fold ...numbers
number.asin() → NUMBER  # maySkip
number.atan() → NUMBER
if number.between(num1?: NUMBER, num2?: NUMBER, includeLower?: boolean, includeUpper?: boolean)  # first empty=false named=includeLower
number.cos() → NUMBER
number.decrement(number?: NUMBER)  # mut
number.degrees() → NUMBER  # maySkip
number.divide(numbers?: NUMBER ×27) → NUMBER  # fold ...numbers
if number.equals(objects?: ANY ×27)  # any empty=false ...objects
if number.exists()  # first empty=true
number.exp() → NUMBER  # maySkip
number.increment(number?: NUMBER)  # mut
if number.isType(state?: MARKER)  # first empty=false
number.log() → NUMBER  # maySkip
number.logBase(base?: NUMBER) → NUMBER  # maySkip
number.max(num2?: NUMBER) → NUMBER  # fold
number.min(num2?: NUMBER) → NUMBER  # fold
number.multiply(numbers: NUMBER ×27) → NUMBER  # fold ...numbers maySkip
if number.notEquals(objects?: ANY ×27)  # all empty=true ...objects
number.pow(degree?: NUMBER) → NUMBER  # fold maySkip
number.radians() → NUMBER
number.remainder(divisor?: NUMBER) → NUMBER  # fold
number.round(scale?: NUMBER, mode?: Rounding) → NUMBER  # fold named=mode
number.sin() → NUMBER
number.sqrt() → NUMBER  # fold maySkip
number.subtract(numbers?: NUMBER ×27) → NUMBER  # fold ...numbers
number.tan() → NUMBER
number.timestamp(pattern?: TEXT, language?: TEXT, format?: TimestampFormat) → TEXT  # named=format maySkip
number.toChar() → TEXT  # fold maySkip

if particle.equals(objects?: ANY ×27)  # any empty=false ...objects
if particle.exists()  # first empty=true
if particle.isType(state?: MARKER)  # first empty=false
if particle.notEquals(objects?: ANY ×27)  # all empty=true ...objects

if potion.equals(objects?: ANY ×27)  # any empty=false ...objects
if potion.exists()  # first empty=true
if potion.isType(state?: MARKER)  # first empty=false
if potion.notEquals(objects?: ANY ×27)  # all empty=true ...objects

set.add(values?: ANY ×27)  # mut ...values
set.clear(values?: ANY ×27)  # mut ...values
if set.contains(value?: ANY)  # any empty=false
set.copy() → SET  # fold maySkip
set.debugText() → TEXT
set.difference(otherSet?: SET)  # mut
if set.equals(objects?: ANY ×27)  # any empty=false ...objects
if set.exists()  # first empty=true
set.intersect(otherSet?: SET)  # mut
if set.isType(state?: MARKER)  # first empty=false
if set.notEquals(objects?: ANY ×27)  # all empty=true ...objects
set.remove(values?: ANY ×27)  # mut ...values
set.size() → NUMBER  # fold miss=0
set.toList() → LIST  # fold
set.union(otherSet?: SET)  # mut

text.changeCase(case?: TextCase) → TEXT  # fold named=case
text.charAt(index?: NUMBER) → TEXT  # fold maySkip
text.charCode() → NUMBER  # fold maySkip
if text.contains(texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)  # any empty=false ...texts named=ignoreCase
if text.endsWith(texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)  # any empty=false ...texts named=ignoreCase
if text.equals(objects?: ANY ×27)  # any empty=false ...objects
if text.exists()  # first empty=true
text.faceVector() → VECTOR  # fold maySkip
text.indexOf(search: TEXT, from?: NUMBER, last?: boolean) → NUMBER  # fold named=last
if text.isType(state?: MARKER)  # first empty=false
text.length() → NUMBER  # fold
if text.matches(regex?: TEXT, ignoreCase?: boolean, match?: Match, ignoreColors?: boolean)  # any empty=false named=ignoreCase
if text.notEquals(objects?: ANY ×27)  # all empty=true ...objects
text.parseNumber() → NUMBER  # fold maySkip
text.regexGroup(regex: TEXT, group?: NUMBER) → TEXT  # maySkip
text.repeat(count?: NUMBER) → TEXT  # fold maySkip
text.replace(search?: TEXT, replacement?: TEXT, ignoreCase?: boolean, ignoreColors?: boolean) → TEXT  # fold named=ignoreCase
text.replaceRegex(regex: TEXT, replace: TEXT, firstOnly?: boolean, ignoreCase?: boolean, multiline?: boolean, literal?: boolean, unixLines?: boolean, comments?: boolean, dotAll?: boolean, canonicalEquivalence?: boolean) → TEXT  # named=firstOnly maySkip
text.slice(start?: NUMBER, end?: NUMBER, mode?: TextRange) → TEXT  # fold named=mode maySkip
text.split(separator?: TEXT) → list<text>  # fold
if text.startsWith(texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)  # any empty=false ...texts named=ignoreCase
text.stripColors() → TEXT  # fold
if text.textEquals(texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)  # any empty=false ...texts named=ignoreCase
text.toComponent(separator?: Separator) → COMPONENT  # named=separator

if unknown.equals(objects?: ANY ×27)  # any empty=false ...objects
if unknown.exists()  # first empty=true
if unknown.isType(state?: MARKER)  # first empty=false
if unknown.notEquals(objects?: ANY ×27)  # all empty=true ...objects

vector.add(vectors: VECTOR ×27) → VECTOR  # fold ...vectors maySkip
vector.align(unitLength?: boolean) → VECTOR  # fold named=unitLength
vector.angle(vector2: VECTOR, unit?: AngleUnit) → NUMBER  # named=unit maySkip
vector.blockFace() → TEXT  # fold
vector.coordinate(axis?: Axis) → NUMBER  # fold named=axis
vector.cross(vector2: VECTOR) → VECTOR  # fold
vector.divide(vector2: VECTOR) → VECTOR  # fold
vector.dot(vector2: VECTOR) → NUMBER  # fold
if vector.equals(objects?: ANY ×27)  # any empty=false ...objects
if vector.exists()  # first empty=true
if vector.isType(state?: MARKER)  # first empty=false
vector.length() → NUMBER  # fold
vector.midpoint(vector2: VECTOR) → VECTOR  # fold
vector.multiply(vector2: VECTOR) → VECTOR  # fold
if vector.notEquals(objects?: ANY ×27)  # all empty=true ...objects
vector.reflect(vector2: VECTOR, scale?: NUMBER) → VECTOR  # fold
vector.rotateAround(vector2: VECTOR, angle?: NUMBER, unit?: AngleUnit) → VECTOR  # named=unit
vector.rotateOnAxis(angle?: NUMBER, axis?: Axis, unit?: AngleUnit) → VECTOR  # named=axis
vector.scale(number?: NUMBER) → VECTOR  # fold
vector.subtract(vectors: VECTOR ×27) → VECTOR  # fold ...vectors maySkip
vector.unpack() → { x?: NUMBER, y?: NUMBER, z?: NUMBER }
vector.withCoordinate(value?: NUMBER, axis?: Axis) → VECTOR  # fold named=axis
vector.withLength(length?: NUMBER) → VECTOR  # fold
```
<!-- END GENERATED DSL -->

## Перед ответом

1. Только .cp. Сверь каждое имя и аргумент со справочником. Метки сигнатуры не входят в код.
2. Проверь типы и выходы. Не вкладывай игровое действие в выражение. В предикате выборки одно условие. Никаких выдуманных функций.
3. Пройди программу для 0, 1 и нескольких игроков. Кто владеет записью? Сколько раз сработает действие? Не изменится ли Current до чтения?
4. Проверь повторный вход, выход, смерть, остановку и повторный старт. Не перезапишутся ли параметры и данные ожидающего вызова? Нет ли двойной награды или списания?
5. Учти размеры рядов и лимиты групп. Если результат не проверен на плоту, не заявляй об успешном запуске.
