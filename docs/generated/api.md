# Справочник MLCT+ · Minecraft Java 1.21.11

[Как читать карточку](../api.md) · [Язык](../language.md) · [Поиск в терминале](../tooling.md#терминал) · [Другие нативные блоки](#другие-нативные-блоки)

Пример поиска по странице — `Player.message` для чата, `Player.actionBar` для строки над предметами, `on PLAYER_JOIN` для входа. В `list.get` замени `list` своей переменной. `?` означает необязательный вход, `×` — вместимость группы. Нажми на ID под карточкой, чтобы открыть оригинал MineLand.

Стрелка показывает результат. [Несколько выходов](../api.md#несколько-выходов) перечислены в позиционном порядке. Значения после `on` в сигнатуре `Value.ID` выбирают цель.

[Blocks](#group-Blocks) · [Bossbar](#group-Bossbar) · [Brewing](#group-Brewing) · [Code](#group-Code) · [Component](#group-Component) · [Container](#group-Container) · [Current](#group-Current) · [Dict](#group-Dict) · [Display](#group-Display) · [Effects](#group-Effects) · [EnderChest](#group-EnderChest) · [Entity](#group-Entity) · [Event](#group-Event) · [Furnace](#group-Furnace) · [Hologram](#group-Hologram) · [Inventory](#group-Inventory) · [Item](#group-Item) · [Jukebox](#group-Jukebox) · [List](#group-List) · [Location](#group-Location) · [Menu](#group-Menu) · [NoteBlock](#group-NoteBlock) · [Number](#group-Number) · [Particles](#group-Particles) · [Player](#group-Player) · [Scoreboard](#group-Scoreboard) · [Select](#group-Select) · [Set](#group-Set) · [Sign](#group-Sign) · [Sound](#group-Sound) · [Spawner](#group-Spawner) · [Text](#group-Text) · [Time](#group-Time) · [Transfer](#group-Transfer) · [Var](#group-Var) · [Vector](#group-Vector) · [World](#group-World) · [component](#group-component) · [dict](#group-dict) · [entityType](#group-entityType) · [item](#group-item) · [list](#group-list) · [location](#group-location) · [number](#group-number) · [on](#group-on) · [particle](#group-particle) · [potion](#group-potion) · [set](#group-set) · [text](#group-text) · [unknown](#group-unknown) · [vector](#group-vector)

## Типы и конструкторы

`number`, `text`, `item`, `location`, `vector`, `potion`, `particle`, `component`, `entityType`, `list`, `dict`, `set`, `unknown`

Ниже указаны имена входов в позиционном порядке. Допустимые пропуски и примеры см. в [руководстве](../language.md#значения).

- `Location(x, y, z, yaw, pitch)`
- `Vector(x, y, z)`
- `Item(id, count, components)`
- `Potion(id, duration, amplifier)`
- `Particle(id)`
- `Entity(id)`
- `Component(value)`
- `Map(entries)`
- `List(…)`
- `Set(…)`
- `Var(key, saved, type)`
- `slots(…)`
- `math(expression)`

## Математика

`sin(a)`, `cos(a)`, `tan(a)`, `ctg(a)`, `asin(a)`, `acos(a)`, `atan(a)`, `atan2(a, b)`, `sinh(a)`, `cosh(a)`, `tanh(a)`, `rad(a)`, `deg(a)`, `sqrt(a)`, `cbrt(a)`, `abs(a)`, `log(a)`, `log2(a)`, `log10(a)`, `exp(a)`, `ceil(a)`, `floor(a)`, `sign(a)`, `round(a)`, `pow(a, b)`, `min(a, b)`, `max(a, b)`, `mod(a, b)`, `fact(a)`, `clamp(a, b, c)`, `lerp(a, b, c)`, `dist(a, b)`, `randint(a, b)`, `random(a, b)`, `randfloat(a, b)`

## Цели и игровые значения

Цели игроков — `@SELECTION`, `@DEFAULT`, `@RANDOM`, `@ALL`, `@KILLER`, `@DAMAGER`, `@SHOOTER`, `@VICTIM`.

Цели сущностей — `@CURRENT`, `@DEFAULT`, `@DEFAULT_ENTITY`, `@KILLER`, `@DAMAGER`, `@SHOOTER`, `@PROJECTILE`, `@VICTIM`, `@RANDOM_ENTITY`, `@ALL_MOBS`, `@ALL_ENTITIES`, `@LAST_LIVING_ENTITY`.

Селекторы для `Value.ID(on: …)` — `CURRENT`, `DEFAULT`, `DEFAULT_ENTITY`, `KILLER`, `DAMAGER`, `SHOOTER`, `PROJECTILE`, `VICTIM`, `LAST_LIVING_ENTITY`.

Роли в `Actor.роль.поле` — `default`, `entity`, `killer`, `damager`, `shooter`, `projectile`, `victim`, `lastLiving`.

<a id="group-Blocks"></a>

## Blocks

### `Blocks.break`

`Blocks.break(at: LOCATION ×36, tool?: ITEM)`

Разрушает блоки как при добыче игроком. Блоки выбрасывают предметы. Выполняется для каждой подходящей цели.

- `at` — Вход. До 36 значений.

- `tool` — Вход. Передайте по имени.

[`GAME_BREAK_BLOCK`](../../resources/LLM.txt#L4877)

### `Blocks.copy`

`Blocks.copy(pos1: LOCATION, pos2: LOCATION, from: LOCATION, paste: LOCATION)`

Копирует блоки области в новое место с учётом бюджета плота. Выполняется для каждой подходящей цели.

- `pos1` — Вход.

- `pos2` — Вход.

- `from` — Вход.

- `paste` — Вход.

[`GAME_COPY_BLOCKS`](../../resources/LLM.txt#L4887)

### `Blocks.fill`

`Blocks.fill(region?: REGION, block?: BLOCK, pos1: LOCATION, pos2?: LOCATION, data?: NUMBER)`

Заполняет прямоугольную область между углами. Область должна целиком помещаться в оставшийся бюджет блоков. Выполняется один раз, входы читаются по первой цели.

- `region` — Два угла через `region(first, second)`.

- `block` — Вход.

- `pos1` — Вход. Передайте по имени.

- `pos2` — Вход. Передайте по имени.

- `data` — Вход. Передайте по имени. Диапазон 0…15.

[`GAME_FILL_REGION_BLOCKS`](../../resources/LLM.txt#L4862)

### `Blocks.generateTree`

`Blocks.generateTree(location: LOCATION, type?: TreeType)`

Пытается вырастить дерево указанного вида у заданной точки. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `type` — Передайте по имени. `TreeType.OAK` — По умолчанию. `TreeType.BIG_OAK` `TreeType.DARK_OAK` `TreeType.SWAMP_OAK` `TreeType.BIRCH` `TreeType.TALL_BIRCH` `TreeType.ACACIA` `TreeType.SPRUCE` `TreeType.TALL_SPRUCE` `TreeType.GIANT_SPRUCE` `TreeType.JUNGLE_BUSH` `TreeType.SMALL_JUNGLE` `TreeType.BIG_JUNGLE` `TreeType.JUNGLE_COCOA` `TreeType.RED_MUSHROOM` `TreeType.BROWN_MUSHROOM` `TreeType.CHORUS`

[`GAME_GENERATE_TREE`](../../resources/LLM.txt#L5023)

### `Blocks.getBlockFace`

`Blocks.getBlockFace(location: LOCATION) → TEXT`

Читает направление блока. Выполняется для каждой подходящей цели.

- `location` — Вход.

[`GAME_GET_BLOCK_FACE`](../../resources/LLM.txt#L5162)

### `Blocks.getBlockName`

`Blocks.getBlockName(location: LOCATION) → TEXT`

Читает пользовательское имя блока по локации. Выполняется для каждой подходящей цели.

- `location` — Вход.

[`GAME_GET_BLOCK_NAME`](../../resources/LLM.txt#L4951)

### `Blocks.matches`

`Blocks.matches(at?: LOCATION, blocks?: ITEM ×36, ignoreVariant?: boolean)`

Сверяет блоки на локациях с переданными образцами. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `at` — Вход.

- `blocks` — Вход. До 36 значений.

- `ignoreVariant` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_GAME_BLOCK_EQUALS`](../../resources/LLM.txt#L8059)

### `Blocks.set`

`Blocks.set(at: LOCATION ×36, block?: BLOCK, preferredBlock?: ITEM, data?: NUMBER)`

Ставит блок на каждой указанной локации. Без предмета очищает позиции. При исчерпании бюджета оставшиеся позиции пропускаются. Выполняется один раз, входы читаются по первой цели.

- `at` — Вход. До 36 значений.

- `block` — Вход.

- `preferredBlock` — Вход. Передайте по имени.

- `data` — Вход. Передайте по имени. Диапазон 0…15.

[`GAME_SET_BLOCK`](../../resources/LLM.txt#L4847)

### `Blocks.setBlockFace`

`Blocks.setBlockFace(location: LOCATION, text: TEXT)`

Меняет направление блока, если блок это поддерживает. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `text` — Вход.

[`GAME_SET_BLOCK_FACE`](../../resources/LLM.txt#L5173)

### `Blocks.setBlockName`

`Blocks.setBlockName(text: TEXT, locations?: LOCATION ×36)`

Меняет пользовательское имя блока по локации. Выполняется для каждой подходящей цели.

- `text` — Вход.

- `locations` — Вход. До 36 значений.

[`GAME_SET_BLOCK_NAME`](../../resources/LLM.txt#L4959)

<a id="group-Bossbar"></a>

## Bossbar

### `Bossbar.create`

`Bossbar.create(name: TEXT, title?: TEXT, color?: BossbarColor, style?: BossbarStyle)`

Создаёт полосу по имени. Уже существующая полоса сохраняет настройки. Выполняется для каждой подходящей цели.

- `name` — Вход.

- `title` — Вход. По умолчанию — пустое значение.

- `color` — Передайте по имени. `BossbarColor.RED` — По умолчанию. `BossbarColor.BLUE` `BossbarColor.YELLOW` `BossbarColor.GREEN` `BossbarColor.PINK` `BossbarColor.WHITE` `BossbarColor.PURPLE`

- `style` — Передайте по имени. `BossbarStyle.SOLID` — По умолчанию. `BossbarStyle.SEGMENTS_6` `BossbarStyle.SEGMENTS_10` `BossbarStyle.SEGMENTS_12` `BossbarStyle.SEGMENTS_20`

[`GAME_CREATE_BOSSBAR`](../../resources/LLM.txt#L5411)

### `Bossbar.hide`

`Bossbar.hide(name: TEXT)`

Скрывает полосу для игрока. Выполняется для каждой подходящей цели.

- `name` — Вход.

[`PLAYER_HIDE_BOSSBAR`](../../resources/LLM.txt#L3495)

### `Bossbar.remove`

`Bossbar.remove(name?: TEXT)`

Удаляет полосу плота по имени. Выполняется для каждой подходящей цели.

- `name` — Вход.

[`GAME_REMOVE_BOSSBAR`](../../resources/LLM.txt#L5427)

### `Bossbar.setColor`

`Bossbar.setColor(name?: TEXT, color?: BossbarColor)`

Меняет цвет полосы. Выполняется для каждой подходящей цели.

- `name` — Вход.

- `color` — Передайте по имени. `BossbarColor.RED` — По умолчанию. `BossbarColor.BLUE` `BossbarColor.YELLOW` `BossbarColor.GREEN` `BossbarColor.PINK` `BossbarColor.WHITE` `BossbarColor.PURPLE`

[`GAME_SET_BOSSBAR_COLOR`](../../resources/LLM.txt#L5442)

### `Bossbar.setProgress`

`Bossbar.setProgress(name?: TEXT, progress: NUMBER)`

Меняет заполнение полосы. Выполняется для каждой подходящей цели.

- `name` — Вход.

- `progress` — Вход. Диапазон 0…100.

[`GAME_SET_BOSSBAR_PROGRESS`](../../resources/LLM.txt#L5460)

### `Bossbar.setStyle`

`Bossbar.setStyle(name?: TEXT, style?: BossbarStyle)`

Меняет деление полосы на сегменты. Выполняется для каждой подходящей цели.

- `name` — Вход.

- `style` — Передайте по имени. `BossbarStyle.SOLID` — По умолчанию. `BossbarStyle.SEGMENTS_6` `BossbarStyle.SEGMENTS_10` `BossbarStyle.SEGMENTS_12` `BossbarStyle.SEGMENTS_20`

[`GAME_SET_BOSSBAR_STYLE`](../../resources/LLM.txt#L5451)

### `Bossbar.setTitle`

`Bossbar.setTitle(name?: TEXT, title?: TEXT)`

Меняет заголовок существующей полосы. Выполняется для каждой подходящей цели.

- `name` — Вход.

- `title` — Вход.

[`GAME_SET_BOSSBAR_TITLE`](../../resources/LLM.txt#L5434)

### `Bossbar.show`

`Bossbar.show(name: TEXT)`

Показывает существующую полосу игроку. Выполняется для каждой подходящей цели.

- `name` — Вход.

[`PLAYER_SHOW_BOSSBAR`](../../resources/LLM.txt#L3486)

<a id="group-Brewing"></a>

## Brewing

### `Brewing.getBrewingTime`

`Brewing.getBrewingTime(location: LOCATION) → NUMBER`

Читает, сколько тиков осталось до окончания варки. Выполняется для каждой подходящей цели.

- `location` — Вход.

[`GAME_GET_BREWING_TIME`](../../resources/LLM.txt#L5086)

### `Brewing.getFuelLevel`

`Brewing.getFuelLevel(location: LOCATION) → NUMBER`

Читает оставшееся число зарядов топлива варочной стойки. Выполняется для каждой подходящей цели.

- `location` — Вход.

[`GAME_GET_FUEL_LEVEL`](../../resources/LLM.txt#L5102)

### `Brewing.setBrewingTime`

`Brewing.setBrewingTime(location: LOCATION, time?: NUMBER)`

Задаёт оставшееся время варки. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `time` — Вход. Единицы — тики. Диапазон 0…32767. По умолчанию — 0.

[`GAME_SET_BREWING_TIME`](../../resources/LLM.txt#L5094)

### `Brewing.setFuelLevel`

`Brewing.setFuelLevel(location: LOCATION, level?: NUMBER)`

Меняет запас топлива варочной стойки. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `level` — Вход. По умолчанию — 1.

[`GAME_SET_FUEL_LEVEL`](../../resources/LLM.txt#L5110)

<a id="group-Code"></a>

## Code

### `Code.callDynamic`

`Code.callDynamic(name?: TEXT, nextTick?: boolean)`

Вызывает функцию по имени, которое вычисляется отдельно для каждой цели.

- `name` — Вход.

- `nextTick` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`GAME_CALL_FUNCTION_WITH_VARIABLE`](../../resources/LLM.txt#L4540)

<a id="group-Component"></a>

## Component

### `Component.combine`

`Component.combine(components?: COMPONENT ×27, separator?: Separator) → COMPONENT`

Соединяет компоненты текста. Выполняется для каждой подходящей цели.

- `components` — Вход. До 27 значений.

- `separator` — Передайте по имени. `Separator.NONE` — Без разделителя. По умолчанию. `Separator.SPACE` — Пробел. `Separator.NEW_LINE` — Перевод строки.

[`VARIABLE_COMBINE_TEXT_COMPONENTS`](../../resources/LLM.txt#L6075)

### `Component.withClick`

`Component.withClick(component: COMPONENT, text: TEXT, action?: ClickAction) → COMPONENT`

Добавляет к текстовому компоненту действие по клику. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `component` — Вход.

- `text` — Вход.

- `action` — Передайте по имени. `ClickAction.SUGGEST` — По умолчанию. `ClickAction.OPEN_URL`

[`VARIABLE_SET_CLICK_EVENT_TO_TEXT_COMPONENT`](../../resources/LLM.txt#L6060)

### `Component.withHover`

`Component.withHover(component: COMPONENT, text: TEXT) → COMPONENT`

Добавляет к текстовому компоненту содержимое при наведении. Выполняется для каждой подходящей цели.

- `component` — Вход.

- `text` — Вход.

[`VARIABLE_SET_HOVER_TO_TEXT_COMPONENT`](../../resources/LLM.txt#L6049)

<a id="group-Container"></a>

## Container

### `Container.addItems`

`Container.addItems(location: LOCATION, items?: ITEM ×36)`

Добавляет предметы в контейнер по локации. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `items` — Вход. До 36 значений.

[`GAME_FILL_HOLDER`](../../resources/LLM.txt#L4903)

### `Container.clear`

`Container.clear(locations?: LOCATION ×18)`

Очищает контейнер в мире. Выполняется для каждой подходящей цели.

- `locations` — Вход. До 18 значений.

[`GAME_EMPTY_HOLDER`](../../resources/LLM.txt#L4933)

### `Container.get`

`Container.get(location: LOCATION, slot: NUMBER) → ITEM`

Читает предмет из одного слота контейнера. Выполняется для каждой подходящей цели. При промахе записывает `AIR`. При некоторых входах запись пропускается.

- `location` — Вход.

- `slot` — Вход.

[`GAME_GET_ITEM_FROM_CONTAINER`](../../resources/LLM.txt#L4967)

### `Container.hasItems`

`Container.hasItems(location?: LOCATION, items?: ITEM ×36, match?: Match)`

Проверяет наличие указанных предметов в контейнере. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `location` — Вход.

- `items` — Вход. До 36 значений.

- `match` — Передайте по имени. `Match.ANY` — По умолчанию. `Match.ALL`

[`IF_GAME_CONTAINER_HAS_ITEM`](../../resources/LLM.txt#L8072)

### `Container.itemsAt`

`Container.itemsAt(at: LOCATION) → list<item>`

Собирает предметы контейнера в список. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

- `at` — Вход.

[`GAME_GET_ITEMS_FROM_CONTAINER`](../../resources/LLM.txt#L5001)

### `Container.removeItems`

`Container.removeItems(location: LOCATION, items?: ITEM ×36)`

Удаляет указанные предметы из контейнера по локации. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `items` — Вход. До 36 значений.

[`GAME_REMOVE_HOLDER_ITEMS`](../../resources/LLM.txt#L4913)

### `Container.set`

`Container.set(location: LOCATION, slot: NUMBER ×36, item?: ITEM, preferredItem?: ITEM)`

Записывает предмет в указанные слоты контейнера. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `slot` — Вход. Диапазон 0…26. До 36 значений.

- `item` — Вход.

- `preferredItem` — Вход. Передайте по имени.

[`GAME_SET_HOLDER_ITEMS`](../../resources/LLM.txt#L4921)

### `Container.setLock`

`Container.setLock(location: LOCATION, key?: TEXT)`

Меняет ключ, которым можно открыть контейнер. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `key` — Вход.

[`GAME_SET_LOCK`](../../resources/LLM.txt#L5046)

### `Container.setLootTable`

`Container.setLootTable(location: LOCATION, key?: TEXT, seed?: NUMBER)`

Назначает контейнеру таблицу добычи. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `key` — Вход.

- `seed` — Вход. По умолчанию — 0.

[`GAME_SET_LOOT_TABLE`](../../resources/LLM.txt#L5035)

<a id="group-Current"></a>

## Current

### `Current.airMaximumValue`

`Current.airMaximumValue → NUMBER`

Максимальный запас воздуха в тиках.

Точная форма — `Value.CURRENT_AIR_MAXIMUM_VALUE(on: …)`.

[`CURRENT_AIR_MAXIMUM_VALUE`](../../resources/LLM.txt#L2182)

### `Current.airRemaining`

`Current.airRemaining → NUMBER`

Оставшийся воздух в тиках.

Точная форма — `Value.CURRENT_AIR_REMAINING(on: …)`.

[`CURRENT_AIR_REMAINING`](../../resources/LLM.txt#L2177)

### `Current.armorPoints`

`Current.armorPoints → NUMBER`

Очки брони цели, от 0 до 30.

Точная форма — `Value.CURRENT_ARMOR_POINTS(on: …)`.

[`CURRENT_ARMOR_POINTS`](../../resources/LLM.txt#L2167)

### `Current.blockAbove`

`Current.blockAbove → LOCATION`

Локация блока на одну клетку выше ног цели. Значение доступно для игрока.

Точная форма — `Value.CURRENT_BLOCK_ABOVE(on: …)`.

[`CURRENT_BLOCK_ABOVE`](../../resources/LLM.txt#L2627)

### `Current.blockUnder`

`Current.blockUnder → LOCATION`

Локация блока под ногами цели.

Точная форма — `Value.CURRENT_BLOCK_UNDER(on: …)`.

[`CURRENT_BLOCK_UNDER`](../../resources/LLM.txt#L2632)

### `Current.bodyRotation`

`Current.bodyRotation → NUMBER`

Горизонтальный угол поворота цели в градусах.

Точная форма — `Value.CURRENT_BODY_ROTATION(on: …)`.

[`CURRENT_BODY_ROTATION`](../../resources/LLM.txt#L2617)

### `Current.boots`

`Current.boots → ITEM`

Копия предмета в слоте ботинок.

Точная форма — `Value.GET_BOOTS_ITEM(on: …)`.

[`GET_BOOTS_ITEM`](../../resources/LLM.txt#L2667)

### `Current.centerOfHitbox`

`Current.centerOfHitbox → LOCATION`

Центр области попадания цели на половине её высоты.

Точная форма — `Value.CURRENT_CENTER_OF_HITBOX(on: …)`.

[`CURRENT_CENTER_OF_HITBOX`](../../resources/LLM.txt#L2622)

### `Current.chatColorsEnabled`

`Current.chatColorsEnabled → ANY`

Цвета в чате. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.CURRENT_CHAT_COLORS_ENABLED(on: …)`.

[`CURRENT_CHAT_COLORS_ENABLED`](../../resources/CP28.txt#L686)

### `Current.chatVisibility`

`Current.chatVisibility → ANY`

Видимость чата. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.CURRENT_CHAT_VISIBILITY(on: …)`.

[`CURRENT_CHAT_VISIBILITY`](../../resources/CP28.txt#L676)

### `Current.chestplate`

`Current.chestplate → ITEM`

Копия предмета в слоте нагрудника.

Точная форма — `Value.GET_CHESTPLATE_ITEM(on: …)`.

[`GET_CHESTPLATE_ITEM`](../../resources/LLM.txt#L2657)

### `Current.compassTarget`

`Current.compassTarget → LOCATION`

Локация, на которую указывает компас игрока. Значение доступно для игрока.

Точная форма — `Value.CURRENT_COMPASS_TARGET(on: …)`.

[`CURRENT_COMPASS_TARGET`](../../resources/LLM.txt#L2637)

### `Current.directionOfProjectile`

`Current.directionOfProjectile → VECTOR`

Вектор скорости снаряда. Для других целей — нулевой вектор.

Точная форма — `Value.CURRENT_DIRECTION_OF_PROJECTILE(on: …)`.

[`CURRENT_DIRECTION_OF_PROJECTILE`](../../resources/LLM.txt#L2287)

### `Current.entityAsItem`

`Current.entityAsItem → ITEM`

Сущность как предмет, например яйцо призыва или лежащий предмет. Чтение без цели прерывает действие.

Точная форма — `Value.ENTITY_AS_ITEM(on: …)`.

[`ENTITY_AS_ITEM`](../../resources/LLM.txt#L2672)

### `Current.entityType`

`Current.entityType → TEXT`

Вид цели в виде текста, например `PLAYER` или `ARMOR_STAND`. Некоторые виды используют старые ID.

Точная форма — `Value.CURRENT_ENTITY_TYPE(on: …)`.

[`CURRENT_ENTITY_TYPE`](../../resources/LLM.txt#L2212)

### `Current.exhaustionValue`

`Current.exhaustionValue → NUMBER`

Истощение игрока. При 4 теряется часть насыщения или сытости.

Точная форма — `Value.CURRENT_EXHAUSTION_VALUE(on: …)`.

[`CURRENT_EXHAUSTION_VALUE`](../../resources/LLM.txt#L2152)

### `Current.eyeLocation`

`Current.eyeLocation → LOCATION`

Локация глаз живой цели с углами взгляда.

Точная форма — `Value.CURRENT_EYE_LOCATION(on: …)`.

[`CURRENT_EYE_LOCATION`](../../resources/LLM.txt#L2592)

### `Current.eyeView`

`Current.eyeView → VECTOR`

Единичный вектор взгляда живой цели.

Точная форма — `Value.CURRENT_EYE_VIEW(on: …)`.

[`CURRENT_EYE_VIEW`](../../resources/LLM.txt#L2597)

### `Current.fallDistance`

`Current.fallDistance → NUMBER`

Расстояние текущего падения в блоках.

Точная форма — `Value.CURRENT_FALL_DISTANCE(on: …)`.

[`CURRENT_FALL_DISTANCE`](../../resources/LLM.txt#L2267)

### `Current.fireTicks`

`Current.fireTicks → NUMBER`

Сколько тиков цель ещё будет гореть.

Точная форма — `Value.CURRENT_FIRE_TICKS(on: …)`.

[`CURRENT_FIRE_TICKS`](../../resources/LLM.txt#L2172)

### `Current.foodLevel`

`Current.foodLevel → NUMBER`

Уровень голода игрока, от 0 до 20.

Точная форма — `Value.CURRENT_FOOD_LEVEL(on: …)`.

[`CURRENT_FOOD_LEVEL`](../../resources/LLM.txt#L2142)

### `Current.gamemode`

`Current.gamemode → TEXT`

Режим игры игрока в виде текста. Значение доступно для игрока.

Точная форма — `Value.CURRENT_GAMEMODE(on: …)`.

[`CURRENT_GAMEMODE`](../../resources/LLM.txt#L2282)

### `Current.health`

`Current.health → NUMBER`

Здоровье цели. Одна единица равна половине сердца.

Точная форма — `Value.CURRENT_HEALTH(on: …)`.

[`CURRENT_HEALTH`](../../resources/LLM.txt#L2127)

### `Current.heldSlot`

`Current.heldSlot → NUMBER`

Активный слот игрока, от 0 до 8. Слева слот 0.

Точная форма — `Value.CURRENT_HELD_SLOT(on: …)`.

[`CURRENT_HELD_SLOT`](../../resources/LLM.txt#L2187)

### `Current.helmet`

`Current.helmet → ITEM`

Копия предмета в слоте шлема.

Точная форма — `Value.GET_HELMET_ITEM(on: …)`.

[`GET_HELMET_ITEM`](../../resources/LLM.txt#L2652)

### `Current.hitboxHeight`

`Current.hitboxHeight → NUMBER`

Высота области попадания цели в блоках.

Точная форма — `Value.CURRENT_HITBOX_HEIGHT(on: …)`.

[`CURRENT_HITBOX_HEIGHT`](../../resources/LLM.txt#L2257)

### `Current.hitboxLength`

`Current.hitboxLength → NUMBER`

Размер области попадания вдоль оси Z в блоках.

Точная форма — `Value.CURRENT_HITBOX_LENGTH(on: …)`.

[`CURRENT_HITBOX_LENGTH`](../../resources/LLM.txt#L2262)

### `Current.hitboxWidth`

`Current.hitboxWidth → NUMBER`

Ширина области попадания цели в блоках. Значение доступно для игрока.

Точная форма — `Value.CURRENT_HITBOX_WIDTH(on: …)`.

[`CURRENT_HITBOX_WIDTH`](../../resources/LLM.txt#L2252)

### `Current.inventorySlots`

`Current.inventorySlots → NUMBER`

Число слотов открытого окна. Без открытого окна — 5.

Точная форма — `Value.CURRENT_INVENTORY_SLOTS(on: …)`.

[`CURRENT_INVENTORY_SLOTS`](../../resources/LLM.txt#L2227)

### `Current.inventoryTitle`

`Current.inventoryTitle → TEXT`

Заголовок открытого инвентаря. Значение доступно для игрока.

Точная форма — `Value.CURRENT_INVENTORY_TITLE(on: …)`.

[`CURRENT_INVENTORY_TITLE`](../../resources/LLM.txt#L2217)

### `Current.inventoryType`

`Current.inventoryType → TEXT`

Тип открытого инвентаря. Без открытого окна — `CRAFTING`. Значение доступно для игрока.

Точная форма — `Value.CURRENT_INVENTORY_TYPE(on: …)`.

[`CURRENT_INVENTORY_TYPE`](../../resources/LLM.txt#L2222)

### `Current.itemFrameItem`

`Current.itemFrameItem → ITEM`

Копия предмета из рамки. Для другой цели возвращается воздух.

Точная форма — `Value.ITEM_FRAME_ITEM(on: …)`.

[`ITEM_FRAME_ITEM`](../../resources/LLM.txt#L2677)

### `Current.itemFrameRotation`

`Current.itemFrameRotation → NUMBER`

Угол предмета в рамке, кратный 45 градусам.

Точная форма — `Value.CURRENT_ITEM_FRAME_ROTATION(on: …)`.

[`CURRENT_ITEM_FRAME_ROTATION`](../../resources/LLM.txt#L2302)

### `Current.languageOfPlayer`

`Current.languageOfPlayer → TEXT`

Язык игрока на сервере, например `RU`. Значение доступно для игрока.

Точная форма — `Value.CURRENT_LANGUAGE_OF_PLAYER(on: …)`.

[`CURRENT_LANGUAGE_OF_PLAYER`](../../resources/LLM.txt#L2237)

### `Current.lastDamageCause`

`Current.lastDamageCause → TEXT`

Причина последнего урона. Если цель ещё не получала урон, чтение может прервать действие.

Точная форма — `Value.CURRENT_LAST_DAMAGE_CAUSE(on: …)`.

[`CURRENT_LAST_DAMAGE_CAUSE`](../../resources/LLM.txt#L2137)

### `Current.leggings`

`Current.leggings → ITEM`

Копия предмета в слоте поножей.

Точная форма — `Value.GET_LEGGINGS_ITEM(on: …)`.

[`GET_LEGGINGS_ITEM`](../../resources/LLM.txt#L2662)

### `Current.localeOfPlayer`

`Current.localeOfPlayer → TEXT`

Локаль клиента, например `ru_ru`. Значение доступно для игрока.

Точная форма — `Value.CURRENT_LOCALE_OF_PLAYER(on: …)`.

[`CURRENT_LOCALE_OF_PLAYER`](../../resources/LLM.txt#L2232)

### `Current.location`

`Current.location → LOCATION`

Локация ног цели с углами взгляда.

Точная форма — `Value.CURRENT_LOCATION(on: …)`.

[`CURRENT_LOCATION`](../../resources/LLM.txt#L2587)

### `Current.mainHand`

`Current.mainHand → ITEM`

Копия предмета в основной руке. Пустая рука даёт воздух.

Точная форма — `Value.MAIN_HAND_ITEM(on: …)`.

[`MAIN_HAND_ITEM`](../../resources/LLM.txt#L2642)

### `Current.maxHealth`

`Current.maxHealth → NUMBER`

Максимальное здоровье цели.

Точная форма — `Value.CURRENT_MAX_HEALTH(on: …)`.

[`CURRENT_MAX_HEALTH`](../../resources/LLM.txt#L2132)

### `Current.name`

`Current.name → TEXT`

Имя игрока, пользовательское имя сущности или имя её вида.

Точная форма — `Value.CURRENT_NAME(on: …)`.

[`CURRENT_NAME`](../../resources/LLM.txt#L2202)

### `Current.offHand`

`Current.offHand → ITEM`

Копия предмета во второй руке. Пустая рука даёт воздух.

Точная форма — `Value.OFFHAND_ITEM(on: …)`.

[`OFFHAND_ITEM`](../../resources/LLM.txt#L2647)

### `Current.particleVisibility`

`Current.particleVisibility → ANY`

Видимость частиц. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.CURRENT_PARTICLE_VISIBILITY(on: …)`.

[`CURRENT_PARTICLE_VISIBILITY`](../../resources/CP28.txt#L666)

### `Current.ping`

`Current.ping → NUMBER`

Задержка соединения игрока в миллисекундах. Значение доступно для игрока.

Точная форма — `Value.CURRENT_PING(on: …)`.

[`CURRENT_PING`](../../resources/LLM.txt#L2192)

### `Current.playerFacingValue`

`Current.playerFacingValue → TEXT`

Сторона света, в которую смотрит цель.

Точная форма — `Value.CURRENT_PLAYER_FACING_VALUE(on: …)`.

[`CURRENT_PLAYER_FACING_VALUE`](../../resources/LLM.txt#L2602)

### `Current.protocolVersion`

`Current.protocolVersion → NUMBER`

Номер сетевого протокола клиента.

Точная форма — `Value.CURRENT_PROTOCOL_VERSION(on: …)`.

[`CURRENT_PROTOCOL_VERSION`](../../resources/LLM.txt#L2242)

### `Current.resourcePackStatus`

`Current.resourcePackStatus → TEXT`

Последний статус обработки набора ресурсов клиента. Значение доступно для игрока.

Точная форма — `Value.CURRENT_RESOURCE_PACK_STATUS(on: …)`.

[`CURRENT_RESOURCE_PACK_STATUS`](../../resources/LLM.txt#L2297)

### `Current.saturationLevel`

`Current.saturationLevel → NUMBER`

Насыщение игрока, от 0 до 20.

Точная форма — `Value.CURRENT_SATURATION_LEVEL(on: …)`.

[`CURRENT_SATURATION_LEVEL`](../../resources/LLM.txt#L2147)

### `Current.spectatorTarget`

`Current.spectatorTarget → TEXT`

UUID сущности, за которой наблюдает игрок. Чтение может прервать действие, если наблюдатель никого не выбрал. Значение доступно для игрока.

Точная форма — `Value.CURRENT_SPECTATOR_TARGET(on: …)`.

[`CURRENT_SPECTATOR_TARGET`](../../resources/LLM.txt#L2292)

### `Current.targetBlockFace`

`Current.targetBlockFace → TEXT`

Сторона блока, на которую смотрит цель, на расстоянии до 120 блоков.

Точная форма — `Value.CURRENT_TARGET_BLOCK_FACE(on: …)`.

[`CURRENT_TARGET_BLOCK_FACE`](../../resources/LLM.txt#L2612)

### `Current.targetBlockLocation`

`Current.targetBlockLocation → LOCATION`

Угол блока, на который смотрит цель, на расстоянии до 120 блоков. При промахе возвращается последняя точка луча.

Точная форма — `Value.CURRENT_TARGET_BLOCK_LOCATION(on: …)`.

[`CURRENT_TARGET_BLOCK_LOCATION`](../../resources/LLM.txt#L2607)

### `Current.targetOfEntity`

`Current.targetOfEntity → TEXT`

UUID сущности, за которой гонится или которую атакует моб.

Точная форма — `Value.CURRENT_TARGET_OF_ENTITY(on: …)`.

[`CURRENT_TARGET_OF_ENTITY`](../../resources/LLM.txt#L2272)

### `Current.textFiltering`

`Current.textFiltering → ANY`

Фильтрация текста. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.CURRENT_TEXT_FILTERING(on: …)`.

[`CURRENT_TEXT_FILTERING`](../../resources/CP28.txt#L671)

### `Current.uuid`

`Current.uuid → TEXT`

UUID цели в виде текста.

Точная форма — `Value.CURRENT_UUID(on: …)`.

[`CURRENT_UUID`](../../resources/LLM.txt#L2207)

### `Current.uuidOfShooter`

`Current.uuidOfShooter → TEXT`

UUID того, кто запустил снаряд.

Точная форма — `Value.CURRENT_UUID_OF_SHOOTER(on: …)`.

[`CURRENT_UUID_OF_SHOOTER`](../../resources/LLM.txt#L2277)

### `Current.velocity`

`Current.velocity → VECTOR`

Вектор скорости цели в блоках за тик.

Точная форма — `Value.CURRENT_VELOCITY(on: …)`.

[`CURRENT_VELOCITY`](../../resources/LLM.txt#L2197)

### `Current.versionOfPlayer`

`Current.versionOfPlayer → TEXT`

Версия клиента в виде имени, например `MINECRAFT_1_21_11`. Значение доступно для игрока.

Точная форма — `Value.CURRENT_VERSION_OF_PLAYER(on: …)`.

[`CURRENT_VERSION_OF_PLAYER`](../../resources/LLM.txt#L2247)

### `Current.viewDistance`

`Current.viewDistance → ANY`

Дальность прорисовки. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.CURRENT_VIEW_DISTANCE(on: …)`.

[`CURRENT_VIEW_DISTANCE`](../../resources/CP28.txt#L681)

### `Current.xp`

`Current.xp → NUMBER`

Доля опыта до следующего уровня, от 0 до 1.

Точная форма — `Value.CURRENT_XP(on: …)`.

[`CURRENT_XP`](../../resources/LLM.txt#L2162)

### `Current.xpLevel`

`Current.xpLevel → NUMBER`

Уровень опыта игрока.

Точная форма — `Value.CURRENT_XP_LEVEL(on: …)`.

[`CURRENT_XP_LEVEL`](../../resources/LLM.txt#L2157)

<a id="group-Dict"></a>

## Dict

### `Dict.copy`

`Dict.copy(inputDict?: MAP) → MAP`

Записывает копию словаря в выходной адрес. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

- `inputDict` — Вход.

[`DICT_COPY`](../../resources/LLM.txt#L7100)

### `Dict.debugText`

`Dict.debugText(dict?: MAP) → TEXT`

Записывает текстовое представление записей словаря. Выполняется для каждой подходящей цели.

- `dict` — Вход.

[`DICT_TO_STRING`](../../resources/LLM.txt#L7122)

### `Dict.fromEntries`

`Dict.fromEntries(keys?: ANY ×9, values?: ANY ×9) → MAP`

Создаёт или заменяет словарь переданными парами ключей и значений. Выполняется для каждой подходящей цели.

- `keys` — Вход. Передайте по имени. До 9 значений.

- `values` — Вход. Передайте по имени. До 9 значений.

[`DICT_CREATE_OR_CLEAR`](../../resources/LLM.txt#L7028)

### `Dict.fromLists`

`Dict.fromLists(keysList?: LIST, valuesList?: LIST) → MAP`

Заполняет словарь попарно из списков ключей и значений. Выполняется для каждой подходящей цели.

- `keysList` — Вход.

- `valuesList` — Вход.

[`DICT_FROM_LISTS`](../../resources/LLM.txt#L7132)

### `Dict.get`

`Dict.get(dict?: MAP, key?: ANY) → ANY`

Читает значение по точному ключу с учётом регистра. При промахе записывает число 0. Вложенная коллекция может разделять содержимое с исходной. Выполняется для каждой подходящей цели.

- `dict` — Вход.

- `key` — Вход. Точное имя ключа. Прописные и строчные буквы различаются.

[`DICT_GET_BY_KEY`](../../resources/LLM.txt#L7050)

### `Dict.hasKey`

`Dict.hasKey(dict?: MAP, key?: ANY)`

Проверяет наличие ключа в словаре. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `dict` — Вход.

- `key` — Вход.

[`IF_VARIABLE_DICT_HAS_KEY`](../../resources/LLM.txt#L7557)

### `Dict.keyAt`

`Dict.keyAt(dict?: MAP, index?: NUMBER) → ANY`

Читает ключ по позиции в порядке словаря. Ключ может быть предметом. Выполняется для каждой подходящей цели. При промахе записывает 0.

- `dict` — Вход.

- `index` — Вход. Позиции начинаются с 1.

[`DICT_KEY_BY_INDEX`](../../resources/LLM.txt#L7145)

### `Dict.keys`

`Dict.keys(dict?: MAP) → list<unknown>`

Записывает ключи словаря в список. Выполняется для каждой подходящей цели.

- `dict` — Вход.

[`DICT_KEYS`](../../resources/LLM.txt#L7078)

### `Dict.keysByValue`

`Dict.keysByValue(dict?: MAP, value: ANY) → list<unknown>`

Собирает в список ключи, у которых совпало значение. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

- `dict` — Вход.

- `value` — Вход.

[`DICT_KEYS_BY_VALUE`](../../resources/LLM.txt#L7169)

### `Dict.merge`

`Dict.merge(mainDict?: MAP [изменяется], mergedDict?: MAP)`

Добавляет записи других словарей в исходный словарь. Выполняется для каждой подходящей цели.

- `mainDict` — Читаемый и изменяемый адрес. При некоторых входах запись пропускается.

- `mergedDict` — Вход.

[`DICT_MERGE`](../../resources/LLM.txt#L7111)

### `Dict.put`

`Dict.put(dict?: MAP [изменяется], key: ANY, value: ANY)`

Записывает значение по ключу в словаре. Целое число 7 и текст «7» совпадают. Предмет сохраняет свой тип. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `dict` — Читаемый и изменяемый адрес.

- `key` — Вход.

- `value` — Вход.

[`DICT_PUT`](../../resources/LLM.txt#L7041)

### `Dict.randomEntry`

`Dict.randomEntry(dict: MAP) → { key?: ANY, value?: ANY }`

Читает ключ и значение одной случайной записи. У пустого словаря оба выхода сохраняют прежние значения. Выполняется для каждой подходящей цели. Выберите результаты слева от `=` по имени через `{…}` или по позиции через `[…]`.

- `dict` — Вход.

[`DICT_RANDOM_ENTRY`](../../resources/CP28.txt#L71)

### `Dict.remove`

`Dict.remove(dict?: MAP [изменяется], key?: ANY)`

Удаляет запись по ключу из словаря. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `dict` — Читаемый и изменяемый адрес.

- `key` — Вход.

[`DICT_REMOVE_BY_KEY`](../../resources/LLM.txt#L7062)

### `Dict.replace`

`Dict.replace(dict: MAP [изменяется], key: ANY, value: ANY) → ANY`

Заменяет значение существующего ключа. При присваивании возвращает прежнее значение. Если ключ отсутствует, словарь и переменная результата остаются без изменений. Выполняется для каждой подходящей цели.

- `dict` — Читаемый и изменяемый адрес.

- `key` — Вход.

- `value` — Вход.

[`DICT_REPLACE`](../../resources/CP28.txt#L61)

### `Dict.reverse`

`Dict.reverse(dict: MAP) → MAP`

Разворачивает порядок записей, сохраняя пары. Без присваивания изменяет исходный словарь. При присваивании пишет в указанный адрес. Выполняется для каждой подходящей цели.

- `dict` — Вход.

[`DICT_REVERSE`](../../resources/CP28.txt#L80)

### `Dict.shuffle`

`Dict.shuffle(dict: MAP) → MAP`

Перемешивает записи, сохраняя пары. Без присваивания изменяет исходный словарь. При присваивании пишет в указанный адрес. Выполняется для каждой подходящей цели.

- `dict` — Вход.

[`DICT_SHUFFLE`](../../resources/CP28.txt#L88)

### `Dict.size`

`Dict.size(dict?: MAP) → NUMBER`

Записывает число записей словаря. Выполняется для каждой подходящей цели. При промахе записывает 0.

- `dict` — Вход.

[`DICT_SIZE`](../../resources/LLM.txt#L7070)

### `Dict.sorted`

`Dict.sorted(inputDict?: MAP, by?: DictOrder, order?: SortOrder) → MAP`

Записывает словарь с новым порядком записей. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

- `inputDict` — Вход.

- `by` — Передайте по имени. `DictOrder.KEY` — По ключу. По умолчанию. `DictOrder.VALUE` — По значению.

- `order` — Передайте по имени. `SortOrder.ASCENDING` — По возрастанию. По умолчанию. `SortOrder.DESCENDING` — По убыванию.

[`DICT_SORT`](../../resources/LLM.txt#L7181)

### `Dict.valueAt`

`Dict.valueAt(dict?: MAP, index?: NUMBER) → ANY`

Читает значение по позиции в порядке словаря. Выполняется для каждой подходящей цели. При промахе записывает 0.

- `dict` — Вход.

- `index` — Вход. Позиции начинаются с 1.

[`DICT_VALUE_BY_INDEX`](../../resources/LLM.txt#L7157)

### `Dict.values`

`Dict.values(dict?: MAP) → LIST`

Записывает значения словаря в список. Выполняется для каждой подходящей цели.

- `dict` — Вход.

[`DICT_VALUES`](../../resources/LLM.txt#L7089)

### `Dict.valuesAt`

`Dict.valuesAt(dict: MAP, indexes: NUMBER ×16, default?: ANY) → [ variables: ANY ×16 ]`

Читает до 16 значений по позициям записей с единицы. При промахе, пропуске индекса или нехватке индексов записывает default или 0. Лишние индексы игнорируются. Выполняется для каждой подходящей цели. Вложенный список разделяет содержимое с источником. Числовой промах сохраняет старый список под тем же именем. Все промахи за один вызов получают один и тот же список, если он передан в `default`. Слева от `=` укажите до 16 позиций в `[…]`. Пропуск `_` занимает одну позицию.

- `dict` — Вход.

- `indexes` — Вход. До 16 значений.

- `default` — Вход. Передайте по имени. По умолчанию — 0.

[`DICT_GET_VALUES_BY_INDEX`](../../resources/CP28.txt#L30)

<a id="group-Display"></a>

## Display

### `Display.interpolate`

`Display.interpolate(duration?: NUMBER, delay?: NUMBER)`

Задаёт интерполяцию преобразования визуализатора. Выполняется для каждой подходящей цели.

- `duration` — Вход. Единицы — тики.

- `delay` — Вход. Единицы — тики.

[`ENTITY_SET_DISPLAY_INTERPOLATION`](../../resources/LLM.txt#L3922)

### `Display.resetBackgroundColor`

`Display.resetBackgroundColor()`

Возвращает исходный фон текста. Выполняется для каждой подходящей цели.

[`ENTITY_RESET_DISPLAY_BACKGROUND_COLOR`](../../resources/LLM.txt#L4004)

### `Display.resetBrightness`

`Display.resetBrightness()`

Возвращает освещение визуализатора от окружающего мира. Выполняется для каждой подходящей цели.

[`ENTITY_RESET_DISPLAY_BRIGHTNESS`](../../resources/LLM.txt#L3905)

### `Display.resetGlowColor`

`Display.resetGlowColor()`

Возвращает обычный цвет светящегося контура. Выполняется для каждой подходящей цели.

[`ENTITY_RESET_DISPLAY_GLOW_COLOR`](../../resources/LLM.txt#L4022)

### `Display.rotateOnAxis`

`Display.rotateOnAxis(axis?: VECTOR, angle?: NUMBER, mode?: RotationMode, unit?: AngleUnit, side?: RotationSide)`

Поворачивает визуализатор вокруг оси. Выполняется для каждой подходящей цели.

- `axis` — Вход.

- `angle` — Вход.

- `mode` — Передайте по имени. `RotationMode.SET` — По умолчанию. `RotationMode.ADD_WORLD` `RotationMode.ADD_LOCAL`

- `unit` — Передайте по имени. `AngleUnit.DEGREES` — Градусы. По умолчанию. `AngleUnit.RADIANS` — Радианы.

- `side` — Передайте по имени. `RotationSide.AFTER_SCALE` — По умолчанию. `RotationSide.BEFORE_SCALE`

[`ENTITY_SET_DISPLAY_AXIS_ROTATION`](../../resources/LLM.txt#L4086)

### `Display.setBackgroundColor`

`Display.setBackgroundColor(color?: TEXT, opacity?: NUMBER)`

Задаёт цвет фона текста. Выполняется для каждой подходящей цели.

- `color` — Вход.

- `opacity` — Вход.

[`ENTITY_SET_DISPLAY_BACKGROUND_COLOR`](../../resources/LLM.txt#L3992)

### `Display.setBillboard`

`Display.setBillboard(mode?: Billboard)`

Задаёт, как визуализатор поворачивается к зрителю. Выполняется для каждой подходящей цели.

- `mode` — `Billboard.FIXED` — По умолчанию. `Billboard.VERTICAL` `Billboard.HORIZONTAL` `Billboard.CENTER`

[`ENTITY_SET_DISPLAY_BILLBOARD`](../../resources/LLM.txt#L3874)

### `Display.setBlock`

`Display.setBlock(block?: BLOCK)`

Меняет блок, показываемый визуализатором. Выполняется для каждой подходящей цели.

- `block` — Вход.

[`ENTITY_SET_DISPLAY_BLOCK`](../../resources/LLM.txt#L4048)

### `Display.setBrightness`

`Display.setBrightness(blockLight?: NUMBER, skyLight?: NUMBER)`

Задаёт освещение визуализатора. Выполняется для каждой подходящей цели.

- `blockLight` — Вход.

- `skyLight` — Вход.

[`ENTITY_SET_DISPLAY_BRIGHTNESS`](../../resources/LLM.txt#L3894)

### `Display.setDirectionRotation`

`Display.setDirectionRotation(direction?: VECTOR, up?: VECTOR, side?: RotationSide)`

Задаёт поворот визуализатора по направлению. Выполняется для каждой подходящей цели.

- `direction` — Вход.

- `up` — Вход.

- `side` — Передайте по имени. `RotationSide.AFTER_SCALE` — По умолчанию. `RotationSide.BEFORE_SCALE`

[`ENTITY_SET_DISPLAY_DIRECTION_ROTATION`](../../resources/LLM.txt#L4101)

### `Display.setEulerRotation`

`Display.setEulerRotation(yaw?: NUMBER, pitch?: NUMBER, roll?: NUMBER, mode?: RotationMode, unit?: AngleUnit, side?: RotationSide)`

Задаёт поворот визуализатора углами. Выполняется для каждой подходящей цели.

- `yaw` — Вход.

- `pitch` — Вход.

- `roll` — Вход.

- `mode` — Передайте по имени. `RotationMode.SET` — По умолчанию. `RotationMode.ADD_WORLD` `RotationMode.ADD_LOCAL`

- `unit` — Передайте по имени. `AngleUnit.DEGREES` — Градусы. По умолчанию. `AngleUnit.RADIANS` — Радианы.

- `side` — Передайте по имени. `RotationSide.AFTER_SCALE` — По умолчанию. `RotationSide.BEFORE_SCALE`

[`ENTITY_SET_DISPLAY_EULER_ROTATION`](../../resources/LLM.txt#L4070)

### `Display.setGlowColor`

`Display.setGlowColor(color?: TEXT)`

Задаёт цвет светящегося контура. Выполняется для каждой подходящей цели.

- `color` — Вход.

[`ENTITY_SET_DISPLAY_GLOW_COLOR`](../../resources/LLM.txt#L4011)

### `Display.setItem`

`Display.setItem(item?: ITEM)`

Меняет предмет, показываемый визуализатором. Выполняется для каждой подходящей цели.

- `item` — Вход.

[`ENTITY_SET_DISPLAY_ITEM`](../../resources/LLM.txt#L4030)

### `Display.setItemTransform`

`Display.setItemTransform(transform?: ItemTransform)`

Задаёт способ отображения предмета. Выполняется для каждой подходящей цели.

- `transform` — `ItemTransform.STANDARD` — По умолчанию. `ItemTransform.THIRD_PERSON_LEFT` `ItemTransform.THIRD_PERSON_RIGHT` `ItemTransform.FIRST_PERSON_LEFT` `ItemTransform.FIRST_PERSON_RIGHT` `ItemTransform.HEAD` `ItemTransform.INVENTORY` `ItemTransform.GROUND` `ItemTransform.FIXED`

[`ENTITY_SET_DISPLAY_ITEM_TRANSFORM`](../../resources/LLM.txt#L4039)

### `Display.setLineWidth`

`Display.setLineWidth(width?: NUMBER)`

Меняет ширину строки текстового визуализатора. Выполняется для каждой подходящей цели.

- `width` — Вход.

[`ENTITY_SET_DISPLAY_LINE_WIDTH`](../../resources/LLM.txt#L3944)

### `Display.setScale`

`Display.setScale(scale?: VECTOR, mode?: UpdateMode)`

Меняет масштаб визуализатора. Выполняется для каждой подходящей цели.

- `scale` — Вход.

- `mode` — Передайте по имени. `UpdateMode.SET` — Заменить значение. По умолчанию. `UpdateMode.ADD` — Прибавить к текущему значению.

[`ENTITY_SET_DISPLAY_SCALE`](../../resources/LLM.txt#L4127)

### `Display.setSeeThrough`

`Display.setSeeThrough(seeThrough?: boolean)`

Управляет видимостью текста сквозь блоки. Выполняется для каждой подходящей цели.

- `seeThrough` — `true` — Включить. По умолчанию. `false` — Выключить.

[`ENTITY_SET_DISPLAY_SEE_THROUGH`](../../resources/LLM.txt#L3982)

### `Display.setShadow`

`Display.setShadow(radius?: NUMBER, opacity?: NUMBER)`

Меняет радиус и силу тени визуализатора. Выполняется для каждой подходящей цели.

- `radius` — Вход.

- `opacity` — Вход.

[`ENTITY_SET_DISPLAY_SHADOW`](../../resources/LLM.txt#L3883)

### `Display.setTeleportDuration`

`Display.setTeleportDuration(duration?: NUMBER)`

Задаёт длительность плавного перемещения визуализатора. Выполняется для каждой подходящей цели.

- `duration` — Вход. Единицы — тики.

[`ENTITY_SET_DISPLAY_TELEPORT_DURATION`](../../resources/LLM.txt#L3912)

### `Display.setText`

`Display.setText(texts?: TEXT ×27, separator?: Separator)`

Меняет текст текстового визуализатора. Выполняется для каждой подходящей цели.

- `texts` — Вход. До 27 значений.

- `separator` — Передайте по имени. `Separator.NONE` — Без разделителя. По умолчанию. `Separator.SPACE` — Пробел. `Separator.NEW_LINE` — Перевод строки.

[`ENTITY_SET_DISPLAY_TEXT`](../../resources/LLM.txt#L3850)

### `Display.setTextAlignment`

`Display.setTextAlignment(alignment?: TextAlignment)`

Выравнивает текст в визуализаторе. Выполняется для каждой подходящей цели.

- `alignment` — `TextAlignment.CENTER` — По умолчанию. `TextAlignment.LEFT` `TextAlignment.RIGHT`

[`ENTITY_SET_DISPLAY_TEXT_ALIGNMENT`](../../resources/LLM.txt#L3964)

### `Display.setTextOpacity`

`Display.setTextOpacity(opacity?: NUMBER)`

Меняет непрозрачность текста. Выполняется для каждой подходящей цели.

- `opacity` — Вход.

[`ENTITY_SET_DISPLAY_TEXT_OPACITY`](../../resources/LLM.txt#L3954)

### `Display.setTextShadow`

`Display.setTextShadow(shadow?: boolean)`

Управляет тенью текста. Выполняется для каждой подходящей цели.

- `shadow` — `true` — Включить. По умолчанию. `false` — Выключить.

[`ENTITY_SET_DISPLAY_TEXT_SHADOW`](../../resources/LLM.txt#L3973)

### `Display.setTransformationMatrix`

`Display.setTransformationMatrix(matrix?: NUMBER ×16)`

Задаёт преобразование визуализатора матрицей. Выполняется для каждой подходящей цели.

- `matrix` — Вход. До 16 значений.

[`ENTITY_SET_DISPLAY_TRANSFORMATION_MATRIX`](../../resources/LLM.txt#L4058)

### `Display.setTranslation`

`Display.setTranslation(translation?: VECTOR, mode?: UpdateMode)`

Меняет смещение визуализатора. Выполняется для каждой подходящей цели.

- `translation` — Вход.

- `mode` — Передайте по имени. `UpdateMode.SET` — Заменить значение. По умолчанию. `UpdateMode.ADD` — Прибавить к текущему значению.

[`ENTITY_SET_DISPLAY_TRANSLATION`](../../resources/LLM.txt#L4115)

### `Display.setViewRange`

`Display.setViewRange(range?: NUMBER)`

Меняет дальность видимости визуализатора. Выполняется для каждой подходящей цели.

- `range` — Вход.

[`ENTITY_SET_DISPLAY_VIEW_RANGE`](../../resources/LLM.txt#L3863)

### `Display.setViewSize`

`Display.setViewSize(width?: NUMBER, height?: NUMBER)`

Меняет размеры области видимости визуализатора. Выполняется для каждой подходящей цели.

- `width` — Вход.

- `height` — Вход.

[`ENTITY_SET_DISPLAY_VIEW_SIZE`](../../resources/LLM.txt#L3933)

### `Display.spawnBlock`

`Display.spawnBlock(at: LOCATION, block?: BLOCK, name?: TEXT)`

Создаёт визуализатор блока. Выполняется для каждой подходящей цели.

- `at` — Вход.

- `block` — Вход.

- `name` — Вход. Передайте по имени.

[`GAME_SPAWN_DISPLAY_BLOCK`](../../resources/LLM.txt#L4781)

### `Display.spawnItem`

`Display.spawnItem(at: LOCATION, item: ITEM, name?: TEXT)`

Создаёт визуализатор предмета. Выполняется для каждой подходящей цели.

- `at` — Вход.

- `item` — Вход.

- `name` — Вход. Передайте по имени.

[`GAME_SPAWN_DISPLAY_ITEM`](../../resources/LLM.txt#L4794)

### `Display.spawnText`

`Display.spawnText(at: LOCATION, parts: TEXT ×27, name?: TEXT, separator?: Separator)`

Создаёт текстовый визуализатор. Выполняется для каждой подходящей цели.

- `at` — Вход.

- `parts` — Вход. До 27 значений.

- `name` — Вход. Передайте по имени.

- `separator` — Передайте по имени. `Separator.NONE` — Без разделителя. По умолчанию. `Separator.SPACE` — Пробел. `Separator.NEW_LINE` — Перевод строки.

[`GAME_SPAWN_DISPLAY_TEXT`](../../resources/LLM.txt#L4765)

<a id="group-Effects"></a>

## Effects

### `Effects.apply`

`Effects.apply(potions?: POTION ×18, duration?: NUMBER, amplifier?: NUMBER, ambientParticles?: boolean, replaceExisting?: boolean)`

Накладывает эффекты на выбранные цели. Выполняется для каждой подходящей цели.

- `potions` — Вход. Единицы — тики. До 18 значений.

- `duration` — Вход. Передайте по имени. Единицы — тики.

- `amplifier` — Вход. Передайте по имени.

- `ambientParticles` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `replaceExisting` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

[`PLAYER_GIVE_POTION_EFFECT`](../../resources/LLM.txt#L3574)

### `Effects.clear`

`Effects.clear()`

Снимает действующие эффекты. Выполняется для каждой подходящей цели.

[`PLAYER_CLEAR_POTION_EFFECTS`](../../resources/LLM.txt#L3589)

### `Effects.has`

`Effects.has(potion: POTION)`

Проверяет наличие эффектов. Проверка должна пройти для всех целей. При пустой выборке условие даёт `false`.

- `potion` — Вход.

[`IF_ENTITY_HAS_EFFECT`](../../resources/LLM.txt#L8035)

### `Effects.remove`

`Effects.remove(potions?: POTION ×18)`

Снимает указанные эффекты. Выполняется для каждой подходящей цели.

- `potions` — Вход. До 18 значений.

[`PLAYER_REMOVE_POTION_EFFECT`](../../resources/LLM.txt#L3594)

<a id="group-EnderChest"></a>

## EnderChest

### `EnderChest.clear`

`EnderChest.clear()`

Очищает эндер-сундук игрока. Выполняется для каждой подходящей цели.

[`PLAYER_CLEAR_ENDER_CHEST_INVENTORY`](../../resources/LLM.txt#L2978)

### `EnderChest.get`

`EnderChest.get(slot: NUMBER) → ITEM`

Читает предмет из указанного слота эндер-сундука. Выполняется для каждой подходящей цели.

- `slot` — Вход. Диапазон 0…26.

[`GAME_GET_ITEM_FROM_ENDER_CHEST`](../../resources/LLM.txt#L4991)

### `EnderChest.set`

`EnderChest.set(slot: NUMBER ×27, item?: ITEM, preferredItem?: ITEM)`

Помещает предмет в указанные слоты эндер-сундука. Выполняется для каждой подходящей цели.

- `slot` — Вход. Диапазон 0…26. До 27 значений.

- `item` — Вход.

- `preferredItem` — Вход. Передайте по имени.

[`GAME_SET_ITEMS_IN_ENDER_CHEST`](../../resources/LLM.txt#L4979)

### `EnderChest.setContents`

`EnderChest.setContents(items?: ITEM ×27, compact?: boolean)`

Заполняет эндер-сундук игрока переданными предметами. Выполняется для каждой подходящей цели.

- `items` — Вход. Диапазон 0…26. До 27 значений.

- `compact` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`PLAYER_SET_ENDER_CHEST_ITEMS`](../../resources/LLM.txt#L2896)

<a id="group-Entity"></a>

## Entity

### `Entity.clearMerchantRecipes`

`Entity.clearMerchantRecipes()`

Очищает торговые предложения. Известны имена слотов и диапазоны переключателей. Смысл индексов и обязательность входов ещё не проверены. Выполняется для каждой подходящей цели.

[`ENTITY_CLEAR_MERCHANT_RECIPES`](../../resources/CP28.txt#L739)

### `Entity.inVehicle`

`Entity.inVehicle()`

Проверяет, едет ли сущность в транспорте. Проверка должна пройти для всех целей. При пустой выборке условие даёт `false`.

[`IF_ENTITY_IN_VEHICLE`](../../resources/LLM.txt#L8045)

### `Entity.isMob`

`Entity.isMob()`

Проверяет, является ли цель мобом. Проверка должна пройти для всех целей. При пустой выборке условие даёт `false`.

[`IF_ENTITY_IS_MOB`](../../resources/LLM.txt#L8014)

### `Entity.isNear`

`Entity.isNear(locations?: LOCATION ×27, range?: NUMBER)`

Проверяет расстояние сущности до заданных точек. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `locations` — Вход. До 27 значений.

- `range` — Вход. Передайте по имени. По умолчанию — 5.

[`IF_ENTITY_IS_NEAR`](../../resources/LLM.txt#L8003)

### `Entity.isNpc`

`Entity.isNpc()`

Проверяет, является ли цель NPC. Проверка должна пройти для всех целей. При пустой выборке условие даёт `false`.

[`IF_ENTITY_IS_NPC`](../../resources/LLM.txt#L8021)

### `Entity.isProjectile`

`Entity.isProjectile()`

Проверяет, является ли цель снарядом. Проверка должна пройти для всех целей. При пустой выборке условие даёт `false`.

[`IF_ENTITY_IS_PROJECTILE`](../../resources/LLM.txt#L8028)

### `Entity.isType`

`Entity.isType(items?: ITEM ×36)`

Проверяет вид сущности. Проверка должна пройти для всех целей. При пустой выборке условие даёт `false`.

- `items` — Вход. До 36 значений.

[`IF_ENTITY_IS_TYPE`](../../resources/LLM.txt#L7968)

### `Entity.isValid`

`Entity.isValid()`

Проверяет, существует ли сущность и доступна ли она коду. Проверка должна пройти для всех целей. При пустой выборке условие даёт `false`.

[`IF_ENTITY_IS_VALID`](../../resources/LLM.txt#L8052)

### `Entity.moveToLocation`

`Entity.moveToLocation(location: LOCATION, speed?: NUMBER)`

Направляет сущность к локации. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `speed` — Вход. Диапазон 0.01…10. По умолчанию — 1.

[`ENTITY_MOVE_TO_LOCATION`](../../resources/LLM.txt#L3337)

### `Entity.nameEquals`

`Entity.nameEquals(name?: TEXT ×36, ignoreCase?: boolean, ignoreColors?: boolean)`

Сравнивает имена сущностей. Проверка должна пройти для всех целей. При пустой выборке условие даёт `false`.

- `name` — Вход. До 36 значений.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreColors` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_ENTITY_NAME_EQUALS`](../../resources/LLM.txt#L7977)

### `Entity.remove`

`Entity.remove()`

Удаляет выбранные сущности. Выполняется для каждой подходящей цели.

[`ENTITY_REMOVE`](../../resources/LLM.txt#L3843)

### `Entity.removeMerchantRecipe`

`Entity.removeMerchantRecipe(position?: ANY)`

Удаляет торговое предложение по позиции. Известны имена слотов и диапазоны переключателей. Смысл индексов и обязательность входов ещё не проверены. Выполняется для каждой подходящей цели.

- `position` — Вход.

[`ENTITY_REMOVE_MERCHANT_RECIPE`](../../resources/CP28.txt#L732)

### `Entity.setDamage`

`Entity.setDamage(damage?: NUMBER)`

Меняет урон сущности. Выполняется для каждой подходящей цели.

- `damage` — Вход.

[`ENTITY_SET_DAMAGE`](../../resources/LLM.txt#L3765)

### `Entity.setGlowing`

`Entity.setGlowing(glowing?: boolean)`

Управляет светящимся контуром сущности. Выполняется для каждой подходящей цели.

- `glowing` — `false` — Выключить. По умолчанию. `true` — Включить.

[`ENTITY_SET_GLOWING`](../../resources/LLM.txt#L3805)

### `Entity.setGravity`

`Entity.setGravity(gravity?: boolean)`

Включает или отключает гравитацию сущности. Выполняется для каждой подходящей цели.

- `gravity` — `true` — Включить. По умолчанию. `false` — Выключить.

[`ENTITY_SET_GRAVITY`](../../resources/LLM.txt#L3825)

### `Entity.setInvulnerable`

`Entity.setInvulnerable(invulnerable?: boolean)`

Включает или отключает неуязвимость сущности. Выполняется для каждой подходящей цели.

- `invulnerable` — `false` — Выключить. По умолчанию. `true` — Включить.

[`ENTITY_SET_INVULNERABLE`](../../resources/LLM.txt#L3834)

### `Entity.setMerchantRecipe`

`Entity.setMerchantRecipe(result?: ANY, price?: ANY, extra?: ANY, position?: ANY, uses?: ANY, maxUses?: ANY, xp?: ANY, multiplier?: ANY, demand?: ANY, special?: ANY, mode?: MARKER, reward?: MARKER, discounts?: MARKER)`

Добавляет или заменяет торговое предложение. Известны имена слотов и диапазоны переключателей. Смысл индексов и обязательность входов ещё не проверены. Выполняется для каждой подходящей цели.

- `result` — Вход.

- `price` — Вход.

- `extra` — Вход. Передайте по имени.

- `position` — Вход. Передайте по имени.

- `uses` — Вход. Передайте по имени.

- `maxUses` — Вход. Передайте по имени.

- `xp` — Вход. Передайте по имени.

- `multiplier` — Вход. Передайте по имени.

- `demand` — Вход. Передайте по имени.

- `special` — Вход. Передайте по имени.

- `mode` — Передайте по имени. `INDEX_0` `INDEX_1`

- `reward` — Передайте по имени. `INDEX_0` `INDEX_1`

- `discounts` — Передайте по имени. `INDEX_0` `INDEX_1`

[`ENTITY_SET_MERCHANT_RECIPE`](../../resources/CP28.txt#L712)

### `Entity.setName`

`Entity.setName(name?: TEXT, alwaysShowName?: boolean)`

Задаёт имя сущности. Выполняется для каждой подходящей цели.

- `name` — Вход.

- `alwaysShowName` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`ENTITY_SET_NAME`](../../resources/LLM.txt#L3753)

### `Entity.setSilent`

`Entity.setSilent(silent?: boolean)`

Управляет звуками сущности. Выполняется для каждой подходящей цели.

- `silent` — `false` — Выключить. По умолчанию. `true` — Включить.

[`ENTITY_SET_SILENT`](../../resources/LLM.txt#L3796)

### `Entity.setSize`

`Entity.setSize(size?: NUMBER)`

Меняет размер сущности, если её вид это поддерживает. Выполняется для каждой подходящей цели.

- `size` — Вход.

[`ENTITY_SET_SIZE`](../../resources/LLM.txt#L3786)

### `Entity.setTarget`

`Entity.setTarget(name?: TEXT)`

Задаёт цель сущности. Выполняется для каждой подходящей цели.

- `name` — Вход.

[`ENTITY_SET_TARGET`](../../resources/LLM.txt#L3775)

### `Entity.setVillagerBiome`

`Entity.setVillagerBiome(biome?: MARKER)`

Меняет облик жителя по биому. Известны имена слотов и диапазоны переключателей. Смысл индексов и обязательность входов ещё не проверены. Выполняется для каждой подходящей цели.

- `biome` — `INDEX_0` `INDEX_1` `INDEX_2` `INDEX_3` `INDEX_4` `INDEX_5` `INDEX_6`

[`ENTITY_SET_VILLAGER_BIOME`](../../resources/CP28.txt#L698)

### `Entity.setVillagerExperience`

`Entity.setVillagerExperience(experience?: ANY)`

Задаёт опыт жителя. Известны имена слотов и диапазоны переключателей. Смысл индексов и обязательность входов ещё не проверены. Выполняется для каждой подходящей цели.

- `experience` — Вход.

[`ENTITY_SET_VILLAGER_EXPERIENCE`](../../resources/CP28.txt#L705)

### `Entity.setVillagerProfession`

`Entity.setVillagerProfession(profession?: MARKER)`

Задаёт профессию жителя. Известны имена слотов и диапазоны переключателей. Смысл индексов и обязательность входов ещё не проверены. Выполняется для каждой подходящей цели.

- `profession` — `INDEX_0` `INDEX_1` `INDEX_2` `INDEX_3` `INDEX_4` `INDEX_5` `INDEX_6` `INDEX_7` `INDEX_8` `INDEX_9` `INDEX_10` `INDEX_11` `INDEX_12` `INDEX_13` `INDEX_14`

[`ENTITY_SET_VILLAGER_PROFESSION`](../../resources/CP28.txt#L691)

### `Entity.standingOnBlock`

`Entity.standingOnBlock(blocks?: ITEM ×18, locations?: LOCATION ×18, ignoreVariant?: boolean)`

Проверяет блок под сущностью. Проверка должна пройти для всех целей. При пустой выборке условие даёт `false`.

- `blocks` — Вход. Передайте по имени. До 18 значений.

- `locations` — Вход. Передайте по имени. До 18 значений.

- `ignoreVariant` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_ENTITY_STANDING_ON_BLOCK`](../../resources/LLM.txt#L7989)

### `Entity.stopMovingToLocation`

`Entity.stopMovingToLocation()`

Останавливает движение сущности к назначенной точке. Выполняется для каждой подходящей цели.

[`ENTITY_STOP_MOVING_TO_LOCATION`](../../resources/LLM.txt#L3348)

<a id="group-Event"></a>

## Event

### `Event.acceleration`

`Event.acceleration → VECTOR`

Вектор скорости отбрасывания из события.

Точная форма — `Value.EVENT_ACCELERATION`.

[`EVENT_ACCELERATION`](../../resources/LLM.txt#L2452)

### `Event.affectedBlocks`

`Event.affectedBlocks → ANY`

Затронутые блоки. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_AFFECTED_BLOCKS`.

[`EVENT_AFFECTED_BLOCKS`](../../resources/CP28.txt#L491)

### `Event.armorStandEquipmentSlot`

`Event.armorStandEquipmentSlot → TEXT`

Слот стойки для брони, с которым взаимодействовали.

Точная форма — `Value.EVENT_ARMOR_STAND_EQUIPMENT_SLOT`.

[`EVENT_ARMOR_STAND_EQUIPMENT_SLOT`](../../resources/LLM.txt#L2527)

### `Event.armorStandItem`

`Event.armorStandItem → ITEM`

Предмет на стойке для брони.

Точная форма — `Value.EVENT_ARMOR_STAND_ITEM`.

[`EVENT_ARMOR_STAND_ITEM`](../../resources/LLM.txt#L2532)

### `Event.bannerPattern`

`Event.bannerPattern → ANY`

Узор знамени. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_BANNER_PATTERN`.

[`EVENT_BANNER_PATTERN`](../../resources/CP28.txt#L496)

### `Event.block`

`Event.block → ITEM`

Блок события как предмет. Для некоторых блоков возвращается предмет, который их ставит.

Точная форма — `Value.EVENT_BLOCK`.

[`EVENT_BLOCK`](../../resources/LLM.txt#L2357)

### `Event.blockFace`

`Event.blockFace → TEXT`

Сторона блока из события. При отсутствии стороны возвращается пустой текст.

Точная форма — `Value.EVENT_BLOCK_FACE`.

[`EVENT_BLOCK_FACE`](../../resources/LLM.txt#L2362)

### `Event.blockLocation`

`Event.blockLocation → LOCATION`

Центр блока события. К целым координатам блока добавлено 0,5 по каждой оси.

Точная форма — `Value.EVENT_BLOCK_LOCATION`.

[`EVENT_BLOCK_LOCATION`](../../resources/LLM.txt#L2337)

### `Event.blockMatches`

`Event.blockMatches(blocks?: ITEM ×18, locations?: LOCATION ×18, ignoreVariant?: boolean)`

Проверяет блок текущего события. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `blocks` — Вход. Передайте по имени. До 18 значений.

- `locations` — Вход. Передайте по имени. До 18 значений.

- `ignoreVariant` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_PLAYER_BLOCK_EQUALS`](../../resources/LLM.txt#L7790)

### `Event.brewingStandFuelPower`

`Event.brewingStandFuelPower → NUMBER`

Число варок, которое даёт топливо.

Точная форма — `Value.EVENT_BREWING_STAND_FUEL_POWER`.

[`EVENT_BREWING_STAND_FUEL_POWER`](../../resources/LLM.txt#L2557)

### `Event.brewTime`

`Event.brewTime → ANY`

Время варения. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_BREW_TIME`.

[`EVENT_BREW_TIME`](../../resources/CP28.txt#L501)

### `Event.cancel`

`Event.cancel()`

Отменяет текущее отменяемое событие. Вызывайте до ожидания. Выполняется один раз, в том числе при пустой выборке.

[`GAME_CANCEL_EVENT`](../../resources/LLM.txt#L4806)

### `Event.cauldronWaterLevelChangeNewLevel`

`Event.cauldronWaterLevelChangeNewLevel → NUMBER`

Уровень жидкости после события, от 0 до 3.

Точная форма — `Value.EVENT_CAULDRON_WATER_LEVEL_CHANGE_NEW_LEVEL`.

[`EVENT_CAULDRON_WATER_LEVEL_CHANGE_NEW_LEVEL`](../../resources/LLM.txt#L2522)

### `Event.cauldronWaterLevelChangeOldLevel`

`Event.cauldronWaterLevelChangeOldLevel → NUMBER`

Уровень жидкости до события, от 0 до 3.

Точная форма — `Value.EVENT_CAULDRON_WATER_LEVEL_CHANGE_OLD_LEVEL`.

[`EVENT_CAULDRON_WATER_LEVEL_CHANGE_OLD_LEVEL`](../../resources/LLM.txt#L2517)

### `Event.cauldronWaterLevelChangeReason`

`Event.cauldronWaterLevelChangeReason → TEXT`

Причина изменения уровня жидкости в котле.

Точная форма — `Value.EVENT_CAULDRON_WATER_LEVEL_CHANGE_REASON`.

[`EVENT_CAULDRON_WATER_LEVEL_CHANGE_REASON`](../../resources/LLM.txt#L2512)

### `Event.chatMessage`

`Event.chatMessage → TEXT`

Текст сообщения текущего события чата.

Точная форма — `Value.EVENT_CHAT_MESSAGE`.

[`EVENT_CHAT_MESSAGE`](../../resources/LLM.txt#L2332)

### `Event.chatMessageEquals`

`Event.chatMessageEquals(messages?: TEXT ×36, ignoreCase?: boolean)`

Сравнивает всё сообщение в PLAYER_CHAT. По умолчанию регистр важен. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `messages` — Вход. Список допустимых сообщений целиком. Для команды укажите её вместе с префиксом. До 36 значений.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_PLAYER_MESSAGE_EQUALS`](../../resources/LLM.txt#L7876)

### `Event.clickedInventoryType`

`Event.clickedInventoryType → TEXT`

Тип инвентаря под курсором. При щелчке за пределами окна возвращается пустой текст.

Точная форма — `Value.EVENT_TYPE_OF_CLICKED_INVENTORY`.

[`EVENT_TYPE_OF_CLICKED_INVENTORY`](../../resources/LLM.txt#L2417)

### `Event.clickedItem`

`Event.clickedItem → ITEM`

Предмет в слоте, по которому щёлкнул игрок.

Точная форма — `Value.EVENT_CLICKED_ITEM`.

[`EVENT_CLICKED_ITEM`](../../resources/LLM.txt#L2352)

### `Event.clickedSlot`

`Event.clickedSlot → NUMBER`

Номер слота, по которому щёлкнул игрок.

Точная форма — `Value.EVENT_CLICKED_SLOT`.

[`EVENT_CLICKED_SLOT`](../../resources/LLM.txt#L2317)

### `Event.clickedSlotIn`

`Event.clickedSlotIn(slots?: NUMBER ×27, dragMatch?: Match)`

Проверяет номер слота из события инвентаря. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `slots` — Вход. Диапазон 0…8. До 27 значений.

- `dragMatch` — Передайте по имени. `Match.ANY` — По умолчанию. `Match.ALL`

[`IF_PLAYER_CLICKED_SLOT_EQUALS`](../../resources/LLM.txt#L7805)

### `Event.closeInventoryReason`

`Event.closeInventoryReason → TEXT`

Причина закрытия инвентаря.

Точная форма — `Value.EVENT_CLOSE_INVENTORY_REASON`.

[`EVENT_CLOSE_INVENTORY_REASON`](../../resources/LLM.txt#L2457)

### `Event.combustDuration`

`Event.combustDuration → NUMBER`

События не заполняют это поле. Оно всегда равно 0.

Точная форма — `Value.EVENT_COMBUST_DURATION`.

[`EVENT_COMBUST_DURATION`](../../resources/LLM.txt#L2492)

### `Event.compostLevelIncrease`

`Event.compostLevelIncrease → ANY`

Увеличение уровня компостера. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_COMPOST_LEVEL_INCREASE`.

[`EVENT_COMPOST_LEVEL_INCREASE`](../../resources/CP28.txt#L506)

### `Event.cookTime`

`Event.cookTime → ANY`

Время приготовления. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_COOK_TIME`.

[`EVENT_COOK_TIME`](../../resources/CP28.txt#L511)

### `Event.cooldownGroup`

`Event.cooldownGroup → ANY`

Группа перезарядки. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_COOLDOWN_GROUP`.

[`EVENT_COOLDOWN_GROUP`](../../resources/CP28.txt#L516)

### `Event.creativeCoinTransactionAmount`

`Event.creativeCoinTransactionAmount → NUMBER`

Число творческих монет в транзакции.

Точная форма — `Value.EVENT_CREATIVE_COIN_TRANSACTION_AMOUNT`.

[`EVENT_CREATIVE_COIN_TRANSACTION_AMOUNT`](../../resources/LLM.txt#L2567)

### `Event.creativeCoinTransactionDisplayName`

`Event.creativeCoinTransactionDisplayName → TEXT`

Видимое название транзакции с творческими монетами.

Точная форма — `Value.EVENT_CREATIVE_COIN_TRANSACTION_DISPLAY_NAME`.

[`EVENT_CREATIVE_COIN_TRANSACTION_DISPLAY_NAME`](../../resources/LLM.txt#L2577)

### `Event.creativeCoinTransactionName`

`Event.creativeCoinTransactionName → TEXT`

Имя транзакции с творческими монетами.

Точная форма — `Value.EVENT_CREATIVE_COIN_TRANSACTION_NAME`.

[`EVENT_CREATIVE_COIN_TRANSACTION_NAME`](../../resources/LLM.txt#L2572)

### `Event.cursorItem`

`Event.cursorItem → ITEM`

Предмет под курсором в событии инвентаря.

Точная форма — `Value.EVENT_CURSOR_ITEM`.

[`EVENT_CURSOR_ITEM`](../../resources/LLM.txt#L2402)

### `Event.damage`

`Event.damage → NUMBER`

Урон текущего события. Одна единица равна половине сердца. В событии без урона — 0.

Точная форма — `Value.EVENT_DAMAGE`.

[`EVENT_DAMAGE`](../../resources/LLM.txt#L2307)

### `Event.damageReason`

`Event.damageReason → TEXT`

Причина урона из события.

Точная форма — `Value.EVENT_DAMAGE_REASON`.

[`EVENT_DAMAGE_REASON`](../../resources/LLM.txt#L2377)

### `Event.eggCount`

`Event.eggCount → ANY`

Количество откладываемых яиц. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_EGG_COUNT`.

[`EVENT_EGG_COUNT`](../../resources/CP28.txt#L521)

### `Event.enchantBonus`

`Event.enchantBonus → ANY`

Бонус книжных полок. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_ENCHANT_BONUS`.

[`EVENT_ENCHANT_BONUS`](../../resources/CP28.txt#L431)

### `Event.enchantButton`

`Event.enchantButton → ANY`

Выбранный вариант зачарования. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_ENCHANT_BUTTON`.

[`EVENT_ENCHANT_BUTTON`](../../resources/CP28.txt#L486)

### `Event.enchantCost`

`Event.enchantCost → ANY`

Требование к уровню опыта зачарования. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_ENCHANT_COST`.

[`EVENT_ENCHANT_COST`](../../resources/CP28.txt#L471)

### `Event.enchantHint`

`Event.enchantHint → ANY`

Подсказка зачарования. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_ENCHANT_HINT`.

[`EVENT_ENCHANT_HINT`](../../resources/CP28.txt#L456)

### `Event.enchantHintLevel`

`Event.enchantHintLevel → ANY`

Уровень зачарования в подсказке. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_ENCHANT_HINT_LEVEL`.

[`EVENT_ENCHANT_HINT_LEVEL`](../../resources/CP28.txt#L466)

### `Event.enchantments`

`Event.enchantments → ANY`

Добавляемые зачарования. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_ENCHANTMENTS`.

[`EVENT_ENCHANTMENTS`](../../resources/CP28.txt#L426)

### `Event.enchantOffers`

`Event.enchantOffers → ANY`

Предложения зачарования. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_ENCHANT_OFFERS`.

[`EVENT_ENCHANT_OFFERS`](../../resources/CP28.txt#L436)

### `Event.endermanEscapeReason`

`Event.endermanEscapeReason → TEXT`

Причина побега эндермена.

Точная форма — `Value.EVENT_ENDERMAN_ESCAPE_REASON`.

[`EVENT_ENDERMAN_ESCAPE_REASON`](../../resources/LLM.txt#L2497)

### `Event.entityName`

`Event.entityName → ANY`

Новое имя сущности. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_ENTITY_NAME`.

[`EVENT_ENTITY_NAME`](../../resources/CP28.txt#L526)

### `Event.entitySpawnReason`

`Event.entitySpawnReason → TEXT`

Причина появления сущности.

Точная форма — `Value.EVENT_ENTITY_SPAWN_REASON`.

[`EVENT_ENTITY_SPAWN_REASON`](../../resources/LLM.txt#L2487)

### `Event.entityTargetReason`

`Event.entityTargetReason → TEXT`

Причина смены цели сущности.

Точная форма — `Value.EVENT_ENTITY_TARGET_REASON`.

[`EVENT_ENTITY_TARGET_REASON`](../../resources/LLM.txt#L2502)

### `Event.exhaustion`

`Event.exhaustion → ANY`

Количество истощения. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_EXHAUSTION`.

[`EVENT_EXHAUSTION`](../../resources/CP28.txt#L531)

### `Event.expAmount`

`Event.expAmount → NUMBER`

Количество опыта в текущем событии.

Точная форма — `Value.EVENT_EXP_AMOUNT`.

[`EVENT_EXP_AMOUNT`](../../resources/LLM.txt#L2437)

### `Event.fatherUuid`

`Event.fatherUuid → TEXT`

UUID одного родителя в событии размножения.

Точная форма — `Value.EVENT_FATHER_UUID`.

[`EVENT_FATHER_UUID`](../../resources/LLM.txt#L2477)

### `Event.finalDamage`

`Event.finalDamage → NUMBER`

Итоговый урон после брони и эффектов. В событии без урона — 0.

Точная форма — `Value.EVENT_FINAL_DAMAGE`.

[`EVENT_FINAL_DAMAGE`](../../resources/LLM.txt#L2312)

### `Event.fishingCaught`

`Event.fishingCaught → ITEM`

Пойманный предмет при `CAUGHT_FISH`. В других случаях — воздух.

Точная форма — `Value.EVENT_FISHING_CAUGHT`.

[`EVENT_FISHING_CAUGHT`](../../resources/LLM.txt#L2372)

### `Event.fishingState`

`Event.fishingState → TEXT`

Стадия рыбалки, например `BITE` или `CAUGHT_FISH`.

Точная форма — `Value.EVENT_FISHING_STATE`.

[`EVENT_FISHING_STATE`](../../resources/LLM.txt#L2367)

### `Event.frameAction`

`Event.frameAction → ANY`

Действие с рамкой. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_FRAME_ACTION`.

[`EVENT_FRAME_ACTION`](../../resources/CP28.txt#L536)

### `Event.furnaceBurnTime`

`Event.furnaceBurnTime → NUMBER`

Время горения топлива в тиках.

Точная форма — `Value.EVENT_FURNACE_BURN_TIME`.

[`EVENT_FURNACE_BURN_TIME`](../../resources/LLM.txt#L2552)

### `Event.furnaceResultItem`

`Event.furnaceResultItem → ITEM`

Результат переплавки.

Точная форма — `Value.EVENT_FURNACE_RESULT_ITEM`.

[`EVENT_FURNACE_RESULT_ITEM`](../../resources/LLM.txt#L2547)

### `Event.furnaceSourceItem`

`Event.furnaceSourceItem → ITEM`

Предмет, который переплавлялся в печи.

Точная форма — `Value.EVENT_FURNACE_SOURCE_ITEM`.

[`EVENT_FURNACE_SOURCE_ITEM`](../../resources/LLM.txt#L2542)

### `Event.hand`

`Event.hand → ANY`

Рука события. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_HAND`.

[`EVENT_HAND`](../../resources/CP28.txt#L541)

### `Event.hangingBreakReason`

`Event.hangingBreakReason → TEXT`

Причина разрушения навесной сущности.

Точная форма — `Value.EVENT_HANGING_BREAK_REASON`.

[`EVENT_HANGING_BREAK_REASON`](../../resources/LLM.txt#L2462)

### `Event.igniteReason`

`Event.igniteReason → TEXT`

Причина возгорания блока.

Точная форма — `Value.EVENT_IGNITE_REASON`.

[`EVENT_IGNITE_REASON`](../../resources/LLM.txt#L2507)

### `Event.input`

`Event.input → ANY`

Нажатые кнопки управления. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_INPUT`.

[`EVENT_INPUT`](../../resources/CP28.txt#L546)

### `Event.interactAction`

`Event.interactAction → TEXT`

Вид взаимодействия с блоком, воздухом или нажимной плитой.

Точная форма — `Value.EVENT_INTERACT_ACTION`.

[`EVENT_INTERACT_ACTION`](../../resources/LLM.txt#L2392)

### `Event.interactionIs`

`Event.interactionIs(action?: Interaction)`

Проверяет вид взаимодействия с блоком. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `action` — `Interaction.RIGHT_CLICK` — По умолчанию. `Interaction.LEFT_CLICK` `Interaction.RIGHT_CLICK_AIR` `Interaction.RIGHT_CLICK_BLOCK` `Interaction.LEFT_CLICK_AIR` `Interaction.LEFT_CLICK_BLOCK` `Interaction.PHYSICAL`

[`IF_PLAYER_BLOCK_INTERACT_ACTION_EQUALS`](../../resources/LLM.txt#L7889)

### `Event.inventoryAction`

`Event.inventoryAction → TEXT`

Действие, которое щелчок выполняет в инвентаре.

Точная форма — `Value.EVENT_INVENTORY_ACTION`.

[`EVENT_INVENTORY_ACTION`](../../resources/LLM.txt#L2407)

### `Event.inventoryClickButton`

`Event.inventoryClickButton(button?: MouseButton)`

Проверяет кнопку, которой щёлкнули в инвентаре. Проверяется первая цель. При пустой выборке условие даёт `true`.

- `button` — `MouseButton.LEFT` — По умолчанию. `MouseButton.RIGHT`

[`IF_PLAYER_LEFT_OR_RIGHT_CLICK`](../../resources/LLM.txt#L7780)

### `Event.inventoryClickType`

`Event.inventoryClickType → TEXT`

Вид щелчка в инвентаре.

Точная форма — `Value.EVENT_INVENTORY_CLICK_TYPE`.

[`EVENT_INVENTORY_CLICK_TYPE`](../../resources/LLM.txt#L2397)

### `Event.inventoryDragType`

`Event.inventoryDragType → TEXT`

Режим распределения предметов при перетаскивании.

Точная форма — `Value.EVENT_INVENTORY_DRAG_TYPE`.

[`EVENT_INVENTORY_DRAG_TYPE`](../../resources/LLM.txt#L2467)

### `Event.item`

`Event.item → ITEM`

Основной предмет события. При его отсутствии возвращается воздух.

Точная форма — `Value.EVENT_ITEM`.

[`EVENT_ITEM`](../../resources/LLM.txt#L2387)

### `Event.itemCooldown`

`Event.itemCooldown → ANY`

Длительность перезарядки предмета. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_ITEM_COOLDOWN`.

[`EVENT_ITEM_COOLDOWN`](../../resources/CP28.txt#L551)

### `Event.itemDamage`

`Event.itemDamage → NUMBER`

Сколько единиц прочности теряет предмет.

Точная форма — `Value.EVENT_ITEM_DAMAGE`.

[`EVENT_ITEM_DAMAGE`](../../resources/LLM.txt#L2382)

### `Event.itemMatches`

`Event.itemMatches(items?: ITEM ×27, ignoreAmount?: boolean, ignoreDurability?: boolean, ignoreName?: boolean, ignoreLore?: boolean, ignoreMetadata?: boolean, ignoreEnchantments?: boolean, ignoreMaterial?: boolean, ignoreFlags?: boolean)`

Сравнивает предмет события с переданными образцами. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `items` — Вход. До 27 значений.

- `ignoreAmount` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreDurability` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreName` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreLore` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreMetadata` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreEnchantments` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreMaterial` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreFlags` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_PLAYER_ITEM_EQUALS`](../../resources/LLM.txt#L7732)

### `Event.itemUseTicks`

`Event.itemUseTicks → ANY`

Время использования предмета. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_ITEM_USE_TICKS`.

[`EVENT_ITEM_USE_TICKS`](../../resources/CP28.txt#L556)

### `Event.lootTable`

`Event.lootTable → ANY`

Таблица добычи. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_LOOT_TABLE`.

[`EVENT_LOOT_TABLE`](../../resources/CP28.txt#L561)

### `Event.loveDuration`

`Event.loveDuration → ANY`

Время готовности к размножению. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_LOVE_DURATION`.

[`EVENT_LOVE_DURATION`](../../resources/CP28.txt#L566)

### `Event.motherUuid`

`Event.motherUuid → TEXT`

UUID второго родителя в событии размножения.

Точная форма — `Value.EVENT_MOTHER_UUID`.

[`EVENT_MOTHER_UUID`](../../resources/LLM.txt#L2482)

### `Event.newAnger`

`Event.newAnger → ANY`

Новый уровень злости вардена. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_NEW_ANGER`.

[`EVENT_NEW_ANGER`](../../resources/CP28.txt#L476)

### `Event.newEquipment`

`Event.newEquipment → ANY`

Новое снаряжение. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_NEW_EQUIPMENT`.

[`EVENT_NEW_EQUIPMENT`](../../resources/CP28.txt#L451)

### `Event.newExperienceLevel`

`Event.newExperienceLevel → NUMBER`

Уровень опыта после изменения.

Точная форма — `Value.EVENT_NEW_EXPERIENCE_LEVEL`.

[`EVENT_NEW_EXPERIENCE_LEVEL`](../../resources/LLM.txt#L2447)

### `Event.newLocation`

`Event.newLocation → LOCATION`

Локация участника после перемещения.

Точная форма — `Value.EVENT_NEW_LOCATION`.

[`EVENT_NEW_LOCATION`](../../resources/LLM.txt#L2347)

### `Event.newMoisture`

`Event.newMoisture → ANY`

Новая влажность грядки. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_NEW_MOISTURE`.

[`EVENT_NEW_MOISTURE`](../../resources/CP28.txt#L571)

### `Event.newPage`

`Event.newPage → ANY`

Следующая страница книги. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_NEW_PAGE`.

[`EVENT_NEW_PAGE`](../../resources/CP28.txt#L576)

### `Event.newProfession`

`Event.newProfession → ANY`

Новая профессия жителя. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_NEW_PROFESSION`.

[`EVENT_NEW_PROFESSION`](../../resources/CP28.txt#L446)

### `Event.newSlot`

`Event.newSlot → NUMBER`

Новый активный слот панели, от 0 до 8.

Точная форма — `Value.EVENT_NEW_SLOT`.

[`EVENT_NEW_SLOT`](../../resources/LLM.txt#L2322)

### `Event.newVaultState`

`Event.newVaultState → ANY`

Новое состояние хранилища. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_NEW_VAULT_STATE`.

[`EVENT_NEW_VAULT_STATE`](../../resources/CP28.txt#L581)

### `Event.oldAnger`

`Event.oldAnger → ANY`

Прежний уровень злости вардена. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_OLD_ANGER`.

[`EVENT_OLD_ANGER`](../../resources/CP28.txt#L461)

### `Event.oldEquipment`

`Event.oldEquipment → ANY`

Прежнее снаряжение. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_OLD_EQUIPMENT`.

[`EVENT_OLD_EQUIPMENT`](../../resources/CP28.txt#L441)

### `Event.oldExperienceLevel`

`Event.oldExperienceLevel → NUMBER`

Уровень опыта до изменения.

Точная форма — `Value.EVENT_OLD_EXPERIENCE_LEVEL`.

[`EVENT_OLD_EXPERIENCE_LEVEL`](../../resources/LLM.txt#L2442)

### `Event.oldLocation`

`Event.oldLocation → LOCATION`

Локация участника до перемещения.

Точная форма — `Value.EVENT_OLD_LOCATION`.

[`EVENT_OLD_LOCATION`](../../resources/LLM.txt#L2342)

### `Event.oldMoisture`

`Event.oldMoisture → ANY`

Прежняя влажность грядки. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_OLD_MOISTURE`.

[`EVENT_OLD_MOISTURE`](../../resources/CP28.txt#L586)

### `Event.oldPage`

`Event.oldPage → ANY`

Прежняя страница книги. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_OLD_PAGE`.

[`EVENT_OLD_PAGE`](../../resources/CP28.txt#L591)

### `Event.oldSignalStrength`

`Event.oldSignalStrength → ANY`

Прежняя сила сигнала. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_OLD_SIGNAL_STRENGTH`.

[`EVENT_OLD_SIGNAL_STRENGTH`](../../resources/CP28.txt#L596)

### `Event.oldSlot`

`Event.oldSlot → NUMBER`

Прежний активный слот панели, от 0 до 8.

Точная форма — `Value.EVENT_OLD_SLOT`.

[`EVENT_OLD_SLOT`](../../resources/LLM.txt#L2327)

### `Event.oldVaultState`

`Event.oldVaultState → ANY`

Прежнее состояние хранилища. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_OLD_VAULT_STATE`.

[`EVENT_OLD_VAULT_STATE`](../../resources/CP28.txt#L601)

### `Event.pageDirection`

`Event.pageDirection → ANY`

Направление перелистывания книги. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_PAGE_DIRECTION`.

[`EVENT_PAGE_DIRECTION`](../../resources/CP28.txt#L606)

### `Event.pointsPurchaseAmount`

`Event.pointsPurchaseAmount → NUMBER`

Число купленных очков. В других событиях — −1.

Точная форма — `Value.EVENT_POINTS_PURCHASE_AMOUNT`.

[`EVENT_POINTS_PURCHASE_AMOUNT`](../../resources/LLM.txt#L2582)

### `Event.potionEffectAction`

`Event.potionEffectAction → ANY`

Вид изменения эффекта зелья. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_POTION_EFFECT_ACTION`.

[`EVENT_POTION_EFFECT_ACTION`](../../resources/CP28.txt#L611)

### `Event.potionEffectCause`

`Event.potionEffectCause → ANY`

Причина изменения эффекта зелья. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_POTION_EFFECT_CAUSE`.

[`EVENT_POTION_EFFECT_CAUSE`](../../resources/CP28.txt#L616)

### `Event.regainHealthAmount`

`Event.regainHealthAmount → NUMBER`

Сколько единиц здоровья восстановилось.

Точная форма — `Value.EVENT_REGAIN_HEALTH_AMOUNT`.

[`EVENT_REGAIN_HEALTH_AMOUNT`](../../resources/LLM.txt#L2427)

### `Event.regainHealthReason`

`Event.regainHealthReason → TEXT`

Причина восстановления здоровья.

Точная форма — `Value.EVENT_REGAIN_HEALTH_REASON`.

[`EVENT_REGAIN_HEALTH_REASON`](../../resources/LLM.txt#L2432)

### `Event.repairCost`

`Event.repairCost → ANY`

Стоимость обработки на наковальне. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_REPAIR_COST`.

[`EVENT_REPAIR_COST`](../../resources/CP28.txt#L621)

### `Event.resourcePackStatus`

`Event.resourcePackStatus → TEXT`

Новый статус обработки набора ресурсов клиентом.

Точная форма — `Value.EVENT_RESOURCE_PACK_STATUS`.

[`EVENT_RESOURCE_PACK_STATUS`](../../resources/LLM.txt#L2562)

### `Event.restore`

`Event.restore()`

Снимает отмену с текущего отменяемого события. Выполняется один раз, в том числе при пустой выборке. Действует в подходящем событии до ожидания.

[`GAME_RETURN_EVENT`](../../resources/LLM.txt#L4815)

### `Event.sculkCharge`

`Event.sculkCharge → ANY`

Заряд распространения скалка. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_SCULK_CHARGE`.

[`EVENT_SCULK_CHARGE`](../../resources/CP28.txt#L626)

### `Event.setDamage`

`Event.setDamage(damage?: NUMBER)`

Меняет величину урона в подходящем событии. Выполняется для каждой подходящей цели. Действует в подходящем событии до ожидания.

- `damage` — Вход. По умолчанию — 1.

[`GAME_SET_DAMAGE_OF_EVENT`](../../resources/LLM.txt#L4834)

### `Event.setItem`

`Event.setItem(item: ITEM)`

Заменяет предмет текущего события, если событие допускает изменение. Выполняется для каждой подходящей цели. Действует в подходящем событии до ожидания.

- `item` — Вход.

[`GAME_SET_ITEMSTACK_OF_EVENT`](../../resources/LLM.txt#L4822)

### `Event.shieldCooldown`

`Event.shieldCooldown → ANY`

Перезарядка щита. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_SHIELD_COOLDOWN`.

[`EVENT_SHIELD_COOLDOWN`](../../resources/CP28.txt#L631)

### `Event.signalStrength`

`Event.signalStrength → ANY`

Новая сила сигнала. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_SIGNAL_STRENGTH`.

[`EVENT_SIGNAL_STRENGTH`](../../resources/CP28.txt#L636)

### `Event.signOpenCause`

`Event.signOpenCause → ANY`

Причина открытия редактора таблички. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_SIGN_OPEN_CAUSE`.

[`EVENT_SIGN_OPEN_CAUSE`](../../resources/CP28.txt#L641)

### `Event.signSide`

`Event.signSide → ANY`

Сторона таблички. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_SIGN_SIDE`.

[`EVENT_SIGN_SIDE`](../../resources/CP28.txt#L646)

### `Event.slotType`

`Event.slotType → TEXT`

Тип слота из события инвентаря.

Точная форма — `Value.EVENT_SLOT_TYPE`.

[`EVENT_SLOT_TYPE`](../../resources/LLM.txt#L2422)

### `Event.spell`

`Event.spell → ANY`

Заклинание сущности. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_SPELL`.

[`EVENT_SPELL`](../../resources/CP28.txt#L481)

### `Event.splitCount`

`Event.splitCount → ANY`

Количество частей слизня. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_SPLIT_COUNT`.

[`EVENT_SPLIT_COUNT`](../../resources/CP28.txt#L651)

### `Event.tntPrimeCause`

`Event.tntPrimeCause → ANY`

Причина активации динамита. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_TNT_PRIME_CAUSE`.

[`EVENT_TNT_PRIME_CAUSE`](../../resources/CP28.txt#L656)

### `Event.treeType`

`Event.treeType → TEXT`

Вид выросшей структуры или дерева.

Точная форма — `Value.EVENT_TREE_TYPE`.

[`EVENT_TREE_TYPE`](../../resources/LLM.txt#L2472)

### `Event.unleashReason`

`Event.unleashReason → TEXT`

Причина снятия поводка.

Точная форма — `Value.EVENT_UNLEASH_REASON`.

[`EVENT_UNLEASH_REASON`](../../resources/LLM.txt#L2537)

### `Event.usedHand`

`Event.usedHand(hand?: Hand)`

Проверяет, какой рукой совершили действие. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `hand` — `Hand.MAIN` — Основная рука. По умолчанию. `Hand.OFF` — Вторая рука.

[`IF_PLAYER_EQUIPMENT_SLOT_EQUALS`](../../resources/LLM.txt#L7899)

### `Event.velocity`

`Event.velocity → VECTOR`

Новая скорость из события или скорость предмета, выброшенного раздатчиком.

Точная форма — `Value.EVENT_VELOCITY`.

[`EVENT_VELOCITY`](../../resources/LLM.txt#L2412)

### `Event.vibrationType`

`Event.vibrationType → ANY`

Тип вибрации. Тип результата и доступность в контексте пока не подтверждены.

Точная форма — `Value.EVENT_VIBRATION_TYPE`.

[`EVENT_VIBRATION_TYPE`](../../resources/CP28.txt#L661)

<a id="group-Furnace"></a>

## Furnace

### `Furnace.getBurnTime`

`Furnace.getBurnTime(location: LOCATION) → NUMBER`

Читает оставшееся время горения топлива в тиках. Выполняется для каждой подходящей цели.

- `location` — Вход.

[`GAME_GET_BURN_TIME`](../../resources/LLM.txt#L5054)

### `Furnace.getCookTime`

`Furnace.getCookTime(location: LOCATION) → NUMBER`

Читает, сколько тиков текущий предмет уже готовится в печи. Выполняется для каждой подходящей цели.

- `location` — Вход.

[`GAME_GET_COOK_TIME`](../../resources/LLM.txt#L5070)

### `Furnace.setBurnTime`

`Furnace.setBurnTime(location: LOCATION, time?: NUMBER)`

Задаёт время горения топлива в печи. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `time` — Вход. Единицы — тики. Диапазон 0…32767. По умолчанию — 0.

[`GAME_SET_BURN_TIME`](../../resources/LLM.txt#L5062)

### `Furnace.setCookTime`

`Furnace.setCookTime(location: LOCATION, time?: NUMBER)`

Меняет прогресс приготовления в печи. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `time` — Вход. Единицы — тики. Диапазон 0…32767. По умолчанию — 0.

[`GAME_SET_COOK_TIME`](../../resources/LLM.txt#L5078)

<a id="group-Hologram"></a>

## Hologram

### `Hologram.create`

`Hologram.create(loc: LOCATION, name: TEXT, texts?: TEXT ×27)`

Создаёт голограмму на локации. Выполняется для каждой подходящей цели.

- `loc` — Вход.

- `name` — Вход.

- `texts` — Вход. До 27 значений.

[`GAME_CREATE_HOLO`](../../resources/LLM.txt#L5281)

### `Hologram.remove`

`Hologram.remove(names?: TEXT ×18)`

Удаляет указанную голограмму. Выполняется для каждой подходящей цели.

- `names` — Вход. До 18 значений.

[`GAME_REMOVE_HOLO`](../../resources/LLM.txt#L5295)

<a id="group-Inventory"></a>

## Inventory

### `Inventory.clear`

`Inventory.clear()`

Очищает инвентарь игрока. Выполняется для каждой подходящей цели.

[`PLAYER_CLEAR_INVENTORY`](../../resources/LLM.txt#L2970)

### `Inventory.get`

`Inventory.get(slot?: NUMBER) → ITEM`

Читает предмет из одного слота инвентаря игрока. Входы читаются по первой цели. При промахе записывает `AIR`. При некоторых входах запись пропускается.

- `slot` — Вход. Диапазон 0…8. По умолчанию — 0.

[`PLAYER_GET_ITEM_FROM_PLAYER_INVENTORY`](../../resources/LLM.txt#L3034)

### `Inventory.isFull`

`Inventory.isFull()`

Проверяет, заполнен ли инвентарь игрока. Проверяется первая цель. При пустой выборке условие даёт `false`.

[`IF_PLAYER_INVENTORY_FULL`](../../resources/LLM.txt#L7941)

### `Inventory.restoreSnapshot`

`Inventory.restoreSnapshot()`

Восстанавливает сохранённый инвентарь игрока. Выполняется для каждой подходящей цели.

[`PLAYER_LOAD_INVENTORY`](../../resources/LLM.txt#L3013)

### `Inventory.saveSnapshot`

`Inventory.saveSnapshot()`

Сохраняет снимок инвентаря игрока для восстановления. Выполняется для каждой подходящей цели.

[`PLAYER_SAVE_INVENTORY`](../../resources/LLM.txt#L3003)

### `Inventory.set`

`Inventory.set(slot: NUMBER ×27, item?: ITEM, preferredItem?: ANY)`

Записывает предмет в указанные слоты инвентаря игрока. Выполняется для каждой подходящей цели.

- `slot` — Вход. Диапазон 0…8. До 27 значений.

- `item` — Вход.

- `preferredItem` — Вход. Передайте по имени.

[`PLAYER_SET_ITEM_TO_PLAYER_INVENTORY`](../../resources/LLM.txt#L3046)

### `Inventory.setContents`

`Inventory.setContents(hotbar?: ITEM ×9, main?: ITEM ×27, emptySlots?: EmptySlots)`

Заполняет точные слоты инвентаря. Позиция переданного значения задаёт слот. Выполняется для каждой подходящей цели.

- `hotbar` — Вход. Передайте по имени. Диапазон 0…8. До 9 значений.

- `main` — Вход. Передайте по имени. Диапазон 9…35. До 27 значений.

- `emptySlots` — Передайте по имени. `EmptySlots.CLEAR` — Очистить пропущенные слоты. По умолчанию. `EmptySlots.KEEP` — Сохранить пропущенные слоты.

[`PLAYER_SET_ITEMS`](../../resources/LLM.txt#L2871)

<a id="group-Item"></a>

## Item

### `Item.addEnchantment`

`Item.addEnchantment(item: ITEM, enchant: TEXT, level?: NUMBER) → ITEM`

Добавляет зачарование с указанным уровнем. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

- `enchant` — Вход. Принимает идентификатор Minecraft.

- `level` — Вход. По умолчанию — 1.

[`VARIABLE_ADD_ENCHANTMENT`](../../resources/LLM.txt#L5706)

### `Item.appendLore`

`Item.appendLore(item: ITEM, lore?: TEXT) → ITEM`

Добавляет строки к описанию предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

- `lore` — Вход.

[`VARIABLE_ADD_ITEM_LORE`](../../resources/LLM.txt#L5642)

### `Item.color`

`Item.color(item: ITEM) → TEXT`

Читает цвет предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

[`VARIABLE_GET_COLOR_OF_ITEM`](../../resources/LLM.txt#L5730)

### `Item.copy`

`Item.copy(item?: ITEM) → ITEM`

Копирует предмет в переменную. Выполняется для каждой подходящей цели.

- `item` — Вход.

[`VARIABLE_SET_ITEM`](../../resources/LLM.txt#L5547)

### `Item.getBookPage`

`Item.getBookPage(book: ITEM, page?: NUMBER) → TEXT`

Читает текст страницы книги. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `book` — Вход.

- `page` — Вход.

[`VARIABLE_GET_BOOK_PAGE`](../../resources/LLM.txt#L5664)

### `Item.getProperty`

`Item.getProperty(item: ITEM, property?: ItemProperty) → ANY`

Читает имя, повреждение или количество в зависимости от выбранного свойства. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

- `property` — Передайте по имени. `ItemProperty.NAME` — Имя предмета. По умолчанию. `ItemProperty.DURABILITY` — Повреждение предмета. `ItemProperty.AMOUNT` — Количество в стопке.

[`VARIABLE_GET_VALUE_FROM_ITEM`](../../resources/LLM.txt#L5555)

### `Item.getTag`

`Item.getTag(item: ITEM, key?: TEXT, path?: TEXT, default?: ANY) → ANY`

Читает значение пользовательской метки предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

- `key` — Вход.

- `path` — Вход.

- `default` — Вход.

[`VARIABLE_GET_CUSTOM_TAG`](../../resources/LLM.txt#L5795)

### `Item.hasEnchantment`

`Item.hasEnchantment(item?: ITEM, enchantment?: TEXT, level?: NUMBER)`

Проверяет наличие зачарования у предмета. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `item` — Вход.

- `enchantment` — Вход. Принимает идентификатор Minecraft.

- `level` — Вход.

[`IF_VARIABLE_ITEM_HAS_ENCHANTMENT`](../../resources/LLM.txt#L7495)

### `Item.hasTag`

`Item.hasTag(item?: ITEM, key?: TEXT, value?: TEXT, path?: TEXT, type?: TagType)`

Проверяет наличие пользовательской метки. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `item` — Вход.

- `key` — Вход.

- `value` — Вход.

- `path` — Вход.

- `type` — Передайте по имени. `TagType.TEXT` — Текстовая метка. По умолчанию. `TagType.NUMBER` — Числовая метка.

[`IF_VARIABLE_ITEM_HAS_CUSTOM_TAG`](../../resources/LLM.txt#L7508)

### `Item.isBlock`

`Item.isBlock(item?: ITEM)`

Проверяет, представляет ли предмет блок. Проверяется первая цель. При пустой выборке условие даёт `true`.

- `item` — Вход.

[`IF_VARIABLE_ITEM_IS_BLOCK`](../../resources/LLM.txt#L7484)

### `Item.isSolid`

`Item.isSolid(item?: ITEM)`

Проверяет, представляет ли предмет твёрдый блок. Проверяется первая цель. При пустой выборке условие даёт `true`.

- `item` — Вход.

[`IF_VARIABLE_ITEM_IS_SOLID`](../../resources/LLM.txt#L7473)

### `Item.lore`

`Item.lore(item: ITEM) → list<text>`

Читает строки описания предмета в список. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

[`VARIABLE_GET_ITEM_LORE`](../../resources/LLM.txt#L5589)

### `Item.matches`

`Item.matches(item?: ITEM, items?: ITEM ×18, ignoreAmount?: boolean, ignoreDurability?: boolean, ignoreName?: boolean, ignoreLore?: boolean, ignoreMetadata?: boolean, ignoreEnchantments?: boolean, ignoreMaterial?: boolean, ignoreFlags?: boolean)`

Сравнивает предмет с образцами с учётом флагов сравнения. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `item` — Вход.

- `items` — Вход. До 18 значений.

- `ignoreAmount` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreDurability` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreName` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreLore` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreMetadata` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreEnchantments` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreMaterial` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreFlags` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_VARIABLE_EQUALS_ITEM`](../../resources/LLM.txt#L7524)

### `Item.material`

`Item.material(item?: ITEM) → TEXT`

Читает идентификатор материала предмета. Выполняется для каждой подходящей цели. При промахе записывает `AIR`.

- `item` — Вход.

[`VARIABLE_GET_ITEM_TYPE`](../../resources/LLM.txt#L5579)

### `Item.playerHead`

`Item.playerHead(text: TEXT, source?: HeadSource) → ITEM`

Создаёт голову с обликом указанного игрока. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `text` — Вход.

- `source` — Передайте по имени. `HeadSource.PLAYER` — По умолчанию. `HeadSource.TEXTURE`

[`VARIABLE_GET_HEAD_OF_PLAYER`](../../resources/LLM.txt#L5763)

### `Item.removeEnchantment`

`Item.removeEnchantment(item: ITEM, enchant: TEXT) → ITEM`

Удаляет указанное зачарование. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

- `enchant` — Вход. Принимает идентификатор Minecraft.

[`VARIABLE_REMOVE_ENCHANTMENT`](../../resources/LLM.txt#L5719)

### `Item.removeLoreLine`

`Item.removeLoreLine(item: ITEM, index?: NUMBER) → ITEM`

Удаляет указанную строку описания. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

- `index` — Вход. По умолчанию — 1.

[`VARIABLE_REMOVE_ITEM_LORE_LINE`](../../resources/LLM.txt#L5653)

### `Item.withAmount`

`Item.withAmount(item: ITEM, amount?: NUMBER) → ITEM`

Задаёт количество предметов в стопке. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

- `amount` — Вход. Диапазон 0…6400. По умолчанию — 1.

[`VARIABLE_SET_ITEM_AMOUNT`](../../resources/LLM.txt#L5600)

### `Item.withBookPage`

`Item.withBookPage(book: ITEM, text?: TEXT, page?: NUMBER) → ITEM`

Меняет текст страницы книги. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `book` — Вход.

- `text` — Вход.

- `page` — Вход.

[`VARIABLE_SET_BOOK_PAGE`](../../resources/LLM.txt#L5693)

### `Item.withColor`

`Item.withColor(item: ITEM, color: TEXT) → ITEM`

Меняет цвет предмета, который можно окрашивать. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

- `color` — Вход.

[`VARIABLE_SET_COLOR_OF_ITEM`](../../resources/LLM.txt#L5741)

### `Item.withDurability`

`Item.withDurability(item: ITEM, durability?: NUMBER) → ITEM`

Меняет значение прочности или повреждения предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

- `durability` — Вход. Диапазон 0…32767. По умолчанию — 0.

[`VARIABLE_SET_ITEM_DURABILITY`](../../resources/LLM.txt#L5609)

### `Item.withFlags`

`Item.withFlags(item: ITEM, enchantments?: ItemFlag, attributes?: ItemFlag, unbreakable?: ItemFlag, potionEffects?: ItemFlag, destroys?: ItemFlag, placedOn?: ItemFlag) → ITEM`

Меняет флаги отображения свойств предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

- `enchantments` — Передайте по имени. `ItemFlag.HIDE` — Скрыть. По умолчанию. `ItemFlag.KEEP` — Сохранить. `ItemFlag.SHOW` — Показать.

- `attributes` — Передайте по имени. `ItemFlag.HIDE` — Скрыть. По умолчанию. `ItemFlag.KEEP` — Сохранить. `ItemFlag.SHOW` — Показать.

- `unbreakable` — Передайте по имени. `ItemFlag.HIDE` — Скрыть. По умолчанию. `ItemFlag.KEEP` — Сохранить. `ItemFlag.SHOW` — Показать.

- `potionEffects` — Передайте по имени. `ItemFlag.HIDE` — Скрыть. По умолчанию. `ItemFlag.KEEP` — Сохранить. `ItemFlag.SHOW` — Показать.

- `destroys` — Передайте по имени. `ItemFlag.HIDE` — Скрыть. По умолчанию. `ItemFlag.KEEP` — Сохранить. `ItemFlag.SHOW` — Показать.

- `placedOn` — Передайте по имени. `ItemFlag.HIDE` — Скрыть. По умолчанию. `ItemFlag.KEEP` — Сохранить. `ItemFlag.SHOW` — Показать.

[`VARIABLE_SET_ITEM_FLAGS`](../../resources/LLM.txt#L5676)

### `Item.withLoreLine`

`Item.withLoreLine(item: ITEM, lore?: TEXT, line?: NUMBER) → ITEM`

Заменяет одну строку описания предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

- `lore` — Вход.

- `line` — Вход. Диапазон 1…256. По умолчанию — 1.

[`VARIABLE_SET_ITEM_LORE`](../../resources/LLM.txt#L5620)

### `Item.withName`

`Item.withName(item: ITEM, name?: TEXT) → ITEM`

Задаёт пользовательское имя предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

- `name` — Вход.

[`VARIABLE_SET_ITEM_NAME`](../../resources/LLM.txt#L5633)

### `Item.withoutTag`

`Item.withoutTag(item: ITEM, key: TEXT, path?: TEXT) → ITEM`

Удаляет пользовательскую метку предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

- `key` — Вход.

- `path` — Вход.

[`VARIABLE_DELETE_CUSTOM_TAG`](../../resources/LLM.txt#L5809)

### `Item.withTag`

`Item.withTag(item: ITEM, key: TEXT, value: ANY, path?: TEXT, type?: TagType) → ITEM`

Добавляет или меняет пользовательскую метку предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

- `key` — Вход.

- `value` — Вход.

- `path` — Вход.

- `type` — Передайте по имени. `TagType.TEXT` — Текстовая метка. По умолчанию. `TagType.NUMBER` — Числовая метка.

[`VARIABLE_CREATE_CUSTOM_TAG`](../../resources/LLM.txt#L5777)

### `Item.withType`

`Item.withType(item?: ITEM, material: TEXT) → ITEM`

Создаёт вариант предмета с другим материалом. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

- `material` — Вход.

[`VARIABLE_SET_ITEM_TYPE`](../../resources/LLM.txt#L5568)

### `Item.withUnbreakable`

`Item.withUnbreakable(item: ITEM, unbreakable?: boolean) → ITEM`

Задаёт признак неразрушимости предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `item` — Вход.

- `unbreakable` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

[`VARIABLE_SET_UNBREAKABLE`](../../resources/LLM.txt#L5753)

<a id="group-Jukebox"></a>

## Jukebox

### `Jukebox.getDisc`

`Jukebox.getDisc(location: LOCATION) → ITEM`

Читает пластинку из проигрывателя. Выполняется для каждой подходящей цели.

- `location` — Вход.

[`GAME_GET_DISC`](../../resources/LLM.txt#L5144)

### `Jukebox.setDisc`

`Jukebox.setDisc(location: LOCATION, item?: ITEM)`

Меняет пластинку в проигрывателе. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `item` — Вход.

[`GAME_SET_DISC`](../../resources/LLM.txt#L5154)

<a id="group-List"></a>

## List

### `List.append`

`List.append(list?: LIST [изменяется], values?: ANY ×27)`

Добавляет значения в конец исходного списка. Если другие переменные ссылаются на него, они увидят изменения. Выполняется для каждой подходящей цели.

- `list` — Читаемый и изменяемый адрес. При некоторых входах запись пропускается.

- `values` — Вход. До 27 значений.

[`LIST_APPEND`](../../resources/LLM.txt#L6886)

### `List.chunk`

`List.chunk(list: LIST, size: NUMBER) → LIST`

Делит список на части указанного размера. Задавай размер больше нуля. Неполная последняя часть сохраняется. Выполняется для каждой подходящей цели.

- `list` — Вход.

- `size` — Вход.

[`LIST_CHUNK`](../../resources/CP28.txt#L42)

### `List.concat`

`List.concat(mainList?: LIST [изменяется], appendedList?: LIST)`

Дописывает элементы других списков в исходный список. Выполняется для каждой подходящей цели.

- `mainList` — Читаемый и изменяемый адрес. При некоторых входах запись пропускается.

- `appendedList` — Вход.

[`LIST_CONCAT`](../../resources/LLM.txt#L6896)

### `List.contains`

`List.contains(list?: LIST, value?: ANY)`

Проверяет, содержится ли значение в списке. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `list` — Вход.

- `value` — Вход.

[`IF_VARIABLE_LIST_CONTAINS`](../../resources/LLM.txt#L7579)

### `List.copy`

`List.copy(inputList?: LIST) → LIST`

Записывает содержимое списка в выходной адрес. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

- `inputList` — Вход.

[`LIST_COPY`](../../resources/LLM.txt#L6907)

### `List.debugText`

`List.debugText(list?: LIST) → TEXT`

Записывает текстовое представление элементов списка. Выполняется для каждой подходящей цели.

- `list` — Вход.

[`LIST_TO_STRING`](../../resources/LLM.txt#L6940)

### `List.distinct`

`List.distinct(list?: LIST [изменяется])`

Удаляет повторяющиеся элементы списка. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `list` — Читаемый и изменяемый адрес.

[`LIST_DISTINCT`](../../resources/LLM.txt#L6987)

### `List.elementEquals`

`List.elementEquals(list?: LIST, index?: NUMBER, values?: ANY ×27)`

Сравнивает элемент по позиции с заданным значением. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `list` — Вход.

- `index` — Вход.

- `values` — Вход. До 27 значений.

[`IF_VARIABLE_LIST_ELEMENT_EQUALS`](../../resources/LLM.txt#L7591)

### `List.flatten`

`List.flatten(list: LIST, deep?: boolean) → LIST`

Раскрывает один уровень вложенных списков. При deep: true раскрывает все уровни. Выполняется для каждой подходящей цели.

- `list` — Вход.

- `deep` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`LIST_FLATTEN`](../../resources/CP28.txt#L51)

### `List.fromValues`

`List.fromValues(values?: ANY ×27) → LIST`

Создаёт или заменяет список указанными элементами. Выполняется для каждой подходящей цели.

- `values` — Вход. До 27 значений.

[`LIST_CREATE_OR_CLEAR`](../../resources/LLM.txt#L6831)

### `List.get`

`List.get(list?: LIST, index?: NUMBER) → ANY`

Читает элемент по позиции с единицы. Дробная часть индекса отбрасывается. При промахе записывает число 0. Вложенная коллекция может разделять содержимое с исходной. Выполняется для каждой подходящей цели.

- `list` — Вход.

- `index` — Вход. Для последнего элемента непустого списка передайте его размер. Позиции начинаются с 1.

[`LIST_GET_BY_INDEX`](../../resources/LLM.txt#L6841)

### `List.getMany`

`List.getMany(list: LIST, indexes: NUMBER ×16, default?: ANY) → [ variables: ANY ×16 ]`

Читает до 16 элементов по индексам с единицы. При промахе, пропуске индекса или нехватке индексов записывает default или 0. Лишние индексы игнорируются. Выполняется для каждой подходящей цели. Вложенный список разделяет содержимое с источником. Числовой промах сохраняет старый список под тем же именем. Все промахи за один вызов получают один и тот же список, если он передан в `default`. Слева от `=` укажите до 16 позиций в `[…]`. Пропуск `_` занимает одну позицию.

- `list` — Вход.

- `indexes` — Вход. До 16 значений.

- `default` — Вход. Передайте по имени. По умолчанию — 0.

[`LIST_GET_VALUES`](../../resources/CP28.txt#L8)

### `List.indexOf`

`List.indexOf(list?: LIST, value: ANY, last?: boolean) → NUMBER`

Ищет позицию элемента с единицы. При отсутствии записывает 0. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

- `list` — Вход.

- `value` — Вход.

- `last` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`LIST_INDEX_OF`](../../resources/LLM.txt#L6964)

### `List.insert`

`List.insert(list?: LIST [изменяется], index?: NUMBER, value: ANY)`

Вставляет элемент в указанную позицию списка. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `list` — Читаемый и изменяемый адрес.

- `index` — Вход. Позиции начинаются с 1.

- `value` — Вход.

[`LIST_INSERT`](../../resources/LLM.txt#L6853)

### `List.isEmpty`

`List.isEmpty(list?: LIST)`

Проверяет, пуст ли список. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `list` — Вход.

[`IF_VARIABLE_LIST_IS_EMPTY`](../../resources/LLM.txt#L7604)

### `List.keepOrRemoveRange`

`List.keepOrRemoveRange(list?: LIST [изменяется], fromIndex?: NUMBER, toIndex?: NUMBER, mode?: ListRange)`

Сохраняет или удаляет диапазон элементов списка по режиму. Выполняется для каждой подходящей цели.

- `list` — Читаемый и изменяемый адрес. При некоторых входах запись пропускается.

- `fromIndex` — Вход.

- `toIndex` — Вход.

- `mode` — Передайте по имени. `ListRange.KEEP` — По умолчанию. `ListRange.REMOVE`

[`LIST_SUBLIST`](../../resources/LLM.txt#L7014)

### `List.random`

`List.random(list?: LIST) → ANY`

Записывает случайный элемент. Если список пуст, запись пропускается и прежнее значение остаётся. Выполняется для каждой подходящей цели.

- `list` — Вход.

[`LIST_RANDOM`](../../resources/LLM.txt#L6977)

### `List.remove`

`List.remove(list?: LIST [изменяется], value: ANY, match?: RemoveMatch)`

Удаляет совпадающие значения из списка. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `list` — Читаемый и изменяемый адрес.

- `value` — Вход.

- `match` — Передайте по имени. `RemoveMatch.FIRST` — Первое совпадение. По умолчанию. `RemoveMatch.LAST` — Последнее совпадение. `RemoveMatch.ALL` — Все совпадения.

[`LIST_REMOVE`](../../resources/LLM.txt#L6952)

### `List.removeAt`

`List.removeAt(list?: LIST [изменяется], index?: NUMBER)`

Удаляет элемент из указанной позиции списка. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `list` — Читаемый и изменяемый адрес. При некоторых входах запись пропускается.

- `index` — Вход. Позиции начинаются с 1.

[`LIST_REMOVE_BY_INDEX`](../../resources/LLM.txt#L6876)

### `List.replace`

`List.replace(list?: LIST [изменяется], index?: NUMBER, value: ANY)`

Меняет элемент в заданной позиции списка. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `list` — Читаемый и изменяемый адрес. При некоторых входах запись пропускается.

- `index` — Вход. Позиции начинаются с 1.

- `value` — Вход.

[`LIST_REPLACE_BY_INDEX`](../../resources/LLM.txt#L6864)

### `List.reverse`

`List.reverse(list?: LIST) → LIST`

Разворачивает список. Без присваивания изменяет исходный список. При присваивании записывает результат по указанному адресу. Выполняется для каждой подходящей цели.

- `list` — Вход.

[`LIST_REVERSE`](../../resources/LLM.txt#L6996)

### `List.shuffle`

`List.shuffle(list?: LIST) → LIST`

Перемешивает элементы списка. Без присваивания изменяет исходный список. При присваивании записывает результат по указанному адресу. Выполняется для каждой подходящей цели.

- `list` — Вход.

[`LIST_SHUFFLE`](../../resources/LLM.txt#L7005)

### `List.size`

`List.size(list?: LIST) → NUMBER`

Записывает число элементов списка. Выполняется для каждой подходящей цели. При промахе записывает 0.

- `list` — Вход.

[`LIST_SIZE`](../../resources/LLM.txt#L6918)

### `List.sorted`

`List.sorted(inputList?: LIST, order?: SortOrder) → LIST`

Записывает отсортированный список. Допустимы списки чисел или списки текста. Смешанный список оставляет прежний выход. Выполняется для каждой подходящей цели.

- `inputList` — Вход.

- `order` — Передайте по имени. `SortOrder.ASCENDING` — По возрастанию. По умолчанию. `SortOrder.DESCENDING` — По убыванию.

[`LIST_SORT`](../../resources/LLM.txt#L6926)

### `List.unpack`

`List.unpack(list: LIST) → [ variables: ANY ×27 ]`

Записывает до 27 элементов по порядку. Пропуск _ сохраняет позицию. Для недостающих элементов записывает 0. Выполняется для каждой подходящей цели. При промахе записывает 0. Вложенный список разделяет содержимое с источником. Числовой промах сохраняет старый список под тем же именем. Слева от `=` укажите до 27 позиций в `[…]`. Пропуск `_` занимает одну позицию.

- `list` — Вход.

[`LIST_UNPACK`](../../resources/CP28.txt#L20)

<a id="group-Location"></a>

## Location

### `Location.blockItem`

`Location.blockItem(location: LOCATION) → ITEM`

Читает блок по координатам как предмет. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `location` — Вход.

[`VARIABLE_GET_BLOCK_FROM_LOCATION`](../../resources/LLM.txt#L6535)

### `Location.centerBetween`

`Location.centerBetween(location: LOCATION, location2: LOCATION) → LOCATION`

Вычисляет середину между двумя локациями. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `location2` — Вход.

[`VARIABLE_GET_CENTER_OF_REGION`](../../resources/LLM.txt#L6561)

### `Location.coordinate`

`Location.coordinate(location?: LOCATION, axis?: LocationAxis) → NUMBER`

Читает одну координату или угол локации. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `location` — Вход.

- `axis` — Передайте по имени. `LocationAxis.X` — По умолчанию. `LocationAxis.Y` `LocationAxis.Z` `LocationAxis.YAW` `LocationAxis.PITCH`

[`VARIABLE_GET_VALUE_FROM_LOC`](../../resources/LLM.txt#L6432)

### `Location.direction`

`Location.direction(location: LOCATION) → VECTOR`

Вычисляет вектор взгляда по углам локации. Выполняется для каждой подходящей цели.

- `location` — Вход.

[`VARIABLE_GET_DIRECTION_OF_LOCATION`](../../resources/LLM.txt#L6504)

### `Location.distance`

`Location.distance(from: LOCATION, to: LOCATION) → NUMBER`

Измеряет расстояние между локациями в блоках. Выполняется для каждой подходящей цели.

- `from` — Вход.

- `to` — Вход.

[`VARIABLE_LOCATIONS_DISTANCE`](../../resources/LLM.txt#L6478)

### `Location.inRegion`

`Location.inRegion(locInRange?: LOCATION, loc1?: LOCATION, loc2?: LOCATION)`

Проверяет, входит ли локация в указанную область. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `locInRange` — Вход.

- `loc1` — Вход.

- `loc2` — Вход.

[`IF_VARIABLE_LOC_IN_RANGE`](../../resources/LLM.txt#L7399)

### `Location.lookAt`

`Location.lookAt(location: LOCATION, location2: LOCATION) → LOCATION`

Поворачивает локацию в сторону другой точки. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `location` — Вход.

- `location2` — Вход.

[`VARIABLE_TURN_LOCATION_TO_ANOTHER_LOCATION`](../../resources/LLM.txt#L6523)

### `Location.randomBetween`

`Location.randomBetween(location: LOCATION, location2: LOCATION, keepDecimals?: boolean) → LOCATION`

Выбирает случайную локацию между двумя углами области. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `location2` — Вход.

- `keepDecimals` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`VARIABLE_GET_RANDOM_LOCATION_FROM_REGION`](../../resources/LLM.txt#L6548)

### `Location.rayTrace`

`Location.rayTrace(start: LOCATION, width?: NUMBER, length?: NUMBER, entities?: LIST, blocks?: BLOCK ×18, collision?: RayCollision, ignorePassable?: boolean, ignoreFluids?: boolean) → { block?: LOCATION, face?: TEXT, uuid?: TEXT, hit?: LOCATION }`

Пускает луч из локации. Записывает выбранные выходы попадания, отсутствующий результат записывает пустым. Выполняется для каждой подходящей цели. Выберите результаты слева от `=` по имени через `{…}` или по позиции через `[…]`.

- `start` — Вход.

- `width` — Вход. Диапазон 0…8. По умолчанию — 0.

- `length` — Вход. По умолчанию — 10.

- `entities` — Вход.

- `blocks` — Вход. До 18 значений.

- `collision` — Передайте по имени. `RayCollision.BLOCKS_AND_ENTITIES` — Блоки и сущности. По умолчанию. `RayCollision.BLOCKS` — Только блоки. `RayCollision.ENTITIES` — Только сущности.

- `ignorePassable` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreFluids` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`VARIABLE_GET_RESULT_OF_RAY_TRACE`](../../resources/LLM.txt#L5523)

### `Location.regionContains`

`Location.regionContains(loc1?: LOCATION, loc2?: LOCATION, loc3?: LOCATION, loc4?: LOCATION, mode?: RegionMatch)`

Проверяет пересечение двух областей или полное включение второй области в первую. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `loc1` — Вход.

- `loc2` — Вход.

- `loc3` — Вход.

- `loc4` — Вход.

- `mode` — Передайте по имени. `RegionMatch.OVERLAP` — По умолчанию. `RegionMatch.CONTAINS`

[`IF_VARIABLE_REGION_CONTAINS_ANOTHER_REGION`](../../resources/LLM.txt#L7412)

### `Location.rounded`

`Location.rounded(location: LOCATION, keepRotation?: boolean, axes?: RoundAxes, to?: BlockPoint) → LOCATION`

Привязывает координаты к углу или центру блока. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `keepRotation` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

- `axes` — Передайте по имени. `RoundAxes.XYZ` — Все оси. По умолчанию. `RoundAxes.XZ` — Горизонтальные оси. `RoundAxes.Y` — Вертикальная ось.

- `to` — Передайте по имени. `BlockPoint.CENTER` — Центр блока. По умолчанию. `BlockPoint.CORNER` — Угол блока.

[`VARIABLE_ROUND_LOCATION`](../../resources/LLM.txt#L6489)

### `Location.unpack`

`Location.unpack(location: LOCATION) → { x?: NUMBER, y?: NUMBER, z?: NUMBER, yaw?: NUMBER, pitch?: NUMBER }`

Раскладывает координаты и углы по указанным выходным переменным. Выполняется для каждой подходящей цели. Выберите результаты слева от `=` по имени через `{…}` или по позиции через `[…]`.

- `location` — Вход.

[`VARIABLE_GET_COORDINATES_OF_LOCATION`](../../resources/LLM.txt#L6442)

### `Location.withCoordinates`

`Location.withCoordinates(location?: LOCATION, yaw?: NUMBER, pitch?: NUMBER, x?: NUMBER, y?: NUMBER, z?: NUMBER, yawMode?: UpdateMode, pitchMode?: UpdateMode, xMode?: UpdateMode, yMode?: UpdateMode, zMode?: UpdateMode) → LOCATION`

Меняет указанные компоненты локации. Остальные компоненты сохраняются. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `location` — Вход.

- `yaw` — Вход.

- `pitch` — Вход.

- `x` — Вход.

- `y` — Вход.

- `z` — Вход.

- `yawMode` — Передайте по имени. `UpdateMode.SET` — Заменить значение. По умолчанию. `UpdateMode.ADD` — Прибавить к текущему значению.

- `pitchMode` — Передайте по имени. `UpdateMode.SET` — Заменить значение. По умолчанию. `UpdateMode.ADD` — Прибавить к текущему значению.

- `xMode` — Передайте по имени. `UpdateMode.SET` — Заменить значение. По умолчанию. `UpdateMode.ADD` — Прибавить к текущему значению.

- `yMode` — Передайте по имени. `UpdateMode.SET` — Заменить значение. По умолчанию. `UpdateMode.ADD` — Прибавить к текущему значению.

- `zMode` — Передайте по имени. `UpdateMode.SET` — Заменить значение. По умолчанию. `UpdateMode.ADD` — Прибавить к текущему значению.

[`VARIABLE_SET_LOCATION_VALUES`](../../resources/LLM.txt#L6456)

### `Location.withDirection`

`Location.withDirection(location: LOCATION, vector: VECTOR) → LOCATION`

Поворачивает локацию вдоль вектора, сохраняя позицию. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `location` — Вход.

- `vector` — Вход.

[`VARIABLE_SET_DIRECTION_OF_LOCATION`](../../resources/LLM.txt#L6512)

<a id="group-Menu"></a>

## Menu

### `Menu.addRow`

`Menu.addRow(items?: ITEM ×9, edge?: MenuEdge)`

Добавляет строку слотов в меню. Выполняется для каждой подходящей цели.

- `items` — Вход. До 9 значений.

- `edge` — Передайте по имени. `MenuEdge.TOP` — По умолчанию. `MenuEdge.BOTTOM`

[`PLAYER_ADD_LINE_IN_THE_MENU`](../../resources/LLM.txt#L3150)

### `Menu.close`

`Menu.close()`

Закрывает открытое меню. Выполняется для каждой подходящей цели.

[`PLAYER_CLOSE_INVENTORY`](../../resources/LLM.txt#L3177)

### `Menu.cursorItemMatches`

`Menu.cursorItemMatches(items?: ITEM ×27, ignoreAmount?: boolean, ignoreDurability?: boolean, ignoreName?: boolean, ignoreLore?: boolean, ignoreMetadata?: boolean, ignoreEnchantments?: boolean, ignoreMaterial?: boolean, ignoreFlags?: boolean)`

Сравнивает предмет под курсором с переданными образцами. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `items` — Вход. До 27 значений.

- `ignoreAmount` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreDurability` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreName` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreLore` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreMetadata` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreEnchantments` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreMaterial` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreFlags` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_PLAYER_CURSOR_ITEM_EQUALS`](../../resources/LLM.txt#L7752)

### `Menu.expand`

`Menu.expand(rows?: NUMBER, items?: ITEM ×27)`

Расширяет открытое меню сундука целыми рядами. Новые предметы добавляются после прежнего содержимого. Выполняется для каждой подходящей цели.

- `rows` — Вход. По умолчанию — 0.

- `items` — Вход. До 27 значений.

[`PLAYER_EXPAND_MENU`](../../resources/LLM.txt#L3101)

### `Menu.get`

`Menu.get(slot?: NUMBER) → ITEM`

Читает предмет из слота открытого меню. Выполняется для каждой подходящей цели. При промахе записывает `AIR`. При некоторых входах запись пропускается.

- `slot` — Вход. По умолчанию — 0.

[`PLAYER_GET_ITEM_FROM_MENU`](../../resources/LLM.txt#L3126)

### `Menu.open`

`Menu.open(title?: TEXT, items?: ITEM ×27, type?: MenuType)`

Открывает меню с заданными названием и содержимым. Выполняется для каждой подходящей цели.

- `title` — Вход.

- `items` — Вход. До 27 значений.

- `type` — Передайте по имени. `MenuType.CHEST` — По умолчанию. `MenuType.DISPENSER` `MenuType.DROPPER` `MenuType.FURNACE` `MenuType.ENCHANTING` `MenuType.BREWING` `MenuType.ANVIL` `MenuType.BEACON` `MenuType.HOPPER` `MenuType.SHULKER_BOX`

[`PLAYER_OPEN_MENU`](../../resources/LLM.txt#L3087)

### `Menu.openBlock`

`Menu.openBlock(location: LOCATION, copy?: boolean)`

Открывает инвентарь блока по локации. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `copy` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`PLAYER_OPEN_CONTAINER_FROM_WORLD`](../../resources/LLM.txt#L3185)

### `Menu.openEntity`

`Menu.openEntity(location: LOCATION, radius?: NUMBER, copy?: boolean)`

Находит сущность с инвентарём около локации и открывает этот инвентарь. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `radius` — Вход. Диапазон -100…100. По умолчанию — 0.1.

- `copy` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`PLAYER_OPEN_ENTITY_INV_FROM_WORLD`](../../resources/LLM.txt#L3201)

### `Menu.removeRows`

`Menu.removeRows(number?: NUMBER, edge?: MenuEdge)`

Убирает строки слотов из меню. Выполняется для каждой подходящей цели.

- `number` — Вход. По умолчанию — 0.

- `edge` — Передайте по имени. `MenuEdge.TOP` — По умолчанию. `MenuEdge.BOTTOM`

[`PLAYER_DELETE_LINES_IN_THE_MENU`](../../resources/LLM.txt#L3163)

### `Menu.set`

`Menu.set(slot: NUMBER ×27, item?: ITEM)`

Меняет содержимое указанных слотов открытого меню. Выполняется для каждой подходящей цели.

- `slot` — Вход. До 27 значений.

- `item` — Вход.

[`PLAYER_SET_ITEM_IN_THE_MENU`](../../resources/LLM.txt#L3114)

### `Menu.setCursorItem`

`Menu.setCursorItem(item?: ITEM)`

Меняет предмет под курсором в открытом меню. Выполняется для каждой подходящей цели.

- `item` — Вход.

[`PLAYER_SET_CURSOR_ITEM`](../../resources/LLM.txt#L2944)

### `Menu.setTitle`

`Menu.setTitle(name?: TEXT)`

Переименовывает открытое меню. Выполняется для каждой подходящей цели.

- `name` — Вход.

[`PLAYER_SET_NAME_OF_MENU`](../../resources/LLM.txt#L3139)

### `Menu.titleEquals`

`Menu.titleEquals(texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)`

Сравнивает заголовок открытого меню. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `texts` — Вход. До 27 значений.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreColors` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_PLAYER_OPEN_TITLE_EQUALS`](../../resources/LLM.txt#L7828)

<a id="group-NoteBlock"></a>

## NoteBlock

### `NoteBlock.playNote`

`NoteBlock.playNote(location: LOCATION, instrument: TEXT)`

Проигрывает ноту нотного блока. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `instrument` — Вход.

[`GAME_PLAY_NOTE`](../../resources/LLM.txt#L5134)

### `NoteBlock.setNote`

`NoteBlock.setNote(location: LOCATION, octave?: NUMBER, note?: Note, accidental?: Accidental)`

Меняет ноту нотного блока. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `octave` — Вход. По умолчанию — 1.

- `note` — Передайте по имени. `Note.G` — По умолчанию. `Note.A` `Note.B` `Note.C` `Note.D` `Note.E` `Note.F`

- `accidental` — Передайте по имени. `Accidental.FLAT` — По умолчанию. `Accidental.NATURAL` `Accidental.SHARP`

[`GAME_SET_NOTE`](../../resources/LLM.txt#L5120)

<a id="group-Number"></a>

## Number

### `Number.abs`

`Number.abs(num?: NUMBER) → NUMBER`

Вычисляет модуль числа. Выполняется для каждой подходящей цели.

- `num` — Вход. По умолчанию — 0.

[`VARIABLE_ABSOLUTE`](../../resources/LLM.txt#L6194)

### `Number.acos`

`Number.acos(num?: NUMBER) → NUMBER`

Вычисляет арккосинус числа. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `num` — Вход. Диапазон -1…1. По умолчанию — 0.

[`VARIABLE_ACOS`](../../resources/LLM.txt#L6270)

### `Number.asin`

`Number.asin(num?: NUMBER) → NUMBER`

Вычисляет арксинус числа. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `num` — Вход. Диапазон -1…1. По умолчанию — 0.

[`VARIABLE_ASIN`](../../resources/LLM.txt#L6259)

### `Number.atan`

`Number.atan(num?: NUMBER) → NUMBER`

Вычисляет арктангенс числа. Выполняется для каждой подходящей цели.

- `num` — Вход. По умолчанию — 0.

[`VARIABLE_ATAN`](../../resources/LLM.txt#L6280)

### `Number.cos`

`Number.cos(num?: NUMBER) → NUMBER`

Вычисляет косинус угла. Выполняется для каждой подходящей цели.

- `num` — Вход. Единицы — радианы. По умолчанию — 0.

[`VARIABLE_COS`](../../resources/LLM.txt#L6231)

### `Number.decrement`

`Number.decrement(variable: VARIABLE [изменяется], number?: NUMBER)`

Вычитает число из переменной. Выполняется для каждой подходящей цели.

- `variable` — Читаемый и изменяемый адрес. При неудаче прежний выход может сохраниться.

- `number` — Вход. По умолчанию — 1.

[`VARIABLE_DECREMENT`](../../resources/LLM.txt#L6156)

### `Number.degrees`

`Number.degrees(num?: NUMBER) → NUMBER`

Переводит радианы в градусы. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `num` — Вход. Единицы — радианы. По умолчанию — 0.

[`VARIABLE_DEGREES`](../../resources/LLM.txt#L6288)

### `Number.difference`

`Number.difference(number?: NUMBER, numbers?: NUMBER ×27) → NUMBER`

Вычитает переданные числа по порядку. Выполняется для каждой подходящей цели.

- `number` — Вход. По умолчанию — 0.

- `numbers` — Вход. До 27 значений.

[`VARIABLE_DIFFERENCE`](../../resources/LLM.txt#L6098)

### `Number.exp`

`Number.exp(num?: NUMBER) → NUMBER`

Возводит число e в заданную степень. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `num` — Вход. По умолчанию — 0.

[`VARIABLE_EXP`](../../resources/LLM.txt#L6332)

### `Number.increment`

`Number.increment(variable: VARIABLE [изменяется], number?: NUMBER)`

Прибавляет число к переменной. Отсутствующее значение считается нулём. Выполняется для каждой подходящей цели.

- `variable` — Читаемый и изменяемый адрес. При неудаче прежний выход может сохраниться.

- `number` — Вход. По умолчанию — 1.

[`VARIABLE_INCREMENT`](../../resources/LLM.txt#L6143)

### `Number.log`

`Number.log(num?: NUMBER) → NUMBER`

Вычисляет натуральный логарифм. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `num` — Вход. По умолчанию — 0.

[`VARIABLE_LOG`](../../resources/LLM.txt#L6298)

### `Number.logBase`

`Number.logBase(argument?: NUMBER, base?: NUMBER) → NUMBER`

Вычисляет логарифм по заданному основанию. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `argument` — Вход. По умолчанию — 0.

- `base` — Вход. По умолчанию — 0.

[`VARIABLE_COMMON_LOG`](../../resources/LLM.txt#L6309)

### `Number.max`

`Number.max(num1?: NUMBER, num2?: NUMBER) → NUMBER`

Выбирает большее из чисел. Выполняется для каждой подходящей цели.

- `num1` — Вход. По умолчанию — 0.

- `num2` — Вход. По умолчанию — 0.

[`VARIABLE_MAX`](../../resources/LLM.txt#L6211)

### `Number.min`

`Number.min(num1?: NUMBER, num2?: NUMBER) → NUMBER`

Выбирает меньшее из чисел. Выполняется для каждой подходящей цели.

- `num1` — Вход. По умолчанию — 0.

- `num2` — Вход. По умолчанию — 0.

[`VARIABLE_MIN`](../../resources/LLM.txt#L6202)

### `Number.perlinNoise`

`Number.perlinNoise(location: LOCATION, seed?: NUMBER, frequency?: NUMBER, octaves?: NUMBER, lacunarity?: NUMBER, persistence?: NUMBER, normalized?: boolean) → NUMBER`

Вычисляет шум Перлина в точке. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `seed` — Вход.

- `frequency` — Вход. По умолчанию — 0.01.

- `octaves` — Вход. Диапазон 1…9. По умолчанию — 4.

- `lacunarity` — Вход. По умолчанию — 2.

- `persistence` — Вход. По умолчанию — 0.5.

- `normalized` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

[`VARIABLE_PERLINE_NOISE`](../../resources/LLM.txt#L6352)

### `Number.pow`

`Number.pow(num?: NUMBER, degree?: NUMBER) → NUMBER`

Возводит число в степень. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `num` — Вход. По умолчанию — 0.

- `degree` — Вход. По умолчанию — 0.

[`VARIABLE_POW`](../../resources/LLM.txt#L6220)

### `Number.product`

`Number.product(number?: NUMBER, numbers: NUMBER ×27) → NUMBER`

Умножает число на переданные множители. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `number` — Вход.

- `numbers` — Вход. До 27 значений.

[`VARIABLE_PRODUCT`](../../resources/LLM.txt#L6107)

### `Number.quotient`

`Number.quotient(number?: NUMBER, numbers?: NUMBER ×27) → NUMBER`

Делит число на переданные делители по порядку. Выполняется для каждой подходящей цели.

- `number` — Вход. По умолчанию — 0.

- `numbers` — Вход. До 27 значений.

[`VARIABLE_QUOTIENT`](../../resources/LLM.txt#L6118)

### `Number.radians`

`Number.radians(num?: NUMBER) → NUMBER`

Переводит градусы в радианы. Выполняется для каждой подходящей цели.

- `num` — Вход. Единицы — градусы. По умолчанию — 0.

[`VARIABLE_RADIANS`](../../resources/LLM.txt#L6342)

### `Number.randomInt`

`Number.randomInt(min?: NUMBER, max?: NUMBER) → NUMBER`

Выбирает случайное целое между заданными границами включительно. Выполняется для каждой подходящей цели.

- `min` — Вход. По умолчанию — 0.

- `max` — Вход. По умолчанию — 0.

[`VARIABLE_RANDOM_NUMBER`](../../resources/LLM.txt#L6169)

### `Number.remainder`

`Number.remainder(dividend?: NUMBER, divisor?: NUMBER) → NUMBER`

Записывает остаток от деления. Выполняется для каждой подходящей цели.

- `dividend` — Вход. По умолчанию — 0.

- `divisor` — Вход. По умолчанию — 0.

[`VARIABLE_REMAINDER`](../../resources/LLM.txt#L6130)

### `Number.round`

`Number.round(number?: NUMBER, scale?: NUMBER, mode?: Rounding) → NUMBER`

Округляет число с заданной точностью и режимом. Выполняется для каждой подходящей цели.

- `number` — Вход. По умолчанию — 0.

- `scale` — Вход. Диапазон -10…10.

- `mode` — Передайте по имени. `Rounding.HALF_UP` — По умолчанию. `Rounding.DOWN` `Rounding.UP`

[`VARIABLE_ROUND`](../../resources/LLM.txt#L6181)

### `Number.simplexNoise`

`Number.simplexNoise(location: LOCATION, seed?: NUMBER, frequency?: NUMBER, octaves?: NUMBER, lacunarity?: NUMBER, persistence?: NUMBER, normalized?: boolean) → NUMBER`

Вычисляет симплексный шум в точке. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `location` — Вход.

- `seed` — Вход.

- `frequency` — Вход. По умолчанию — 0.01.

- `octaves` — Вход. Диапазон 1…9. По умолчанию — 4.

- `lacunarity` — Вход. По умолчанию — 2.

- `persistence` — Вход. По умолчанию — 0.5.

- `normalized` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

[`VARIABLE_SIMPLEX_NOISE`](../../resources/LLM.txt#L6367)

### `Number.sin`

`Number.sin(num?: NUMBER) → NUMBER`

Вычисляет синус угла. Выполняется для каждой подходящей цели.

- `num` — Вход. Единицы — радианы. По умолчанию — 0.

[`VARIABLE_SIN`](../../resources/LLM.txt#L6241)

### `Number.sqrt`

`Number.sqrt(num?: NUMBER) → NUMBER`

Вычисляет квадратный корень. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `num` — Вход. По умолчанию — 0.

[`VARIABLE_SQRT`](../../resources/LLM.txt#L6322)

### `Number.sum`

`Number.sum(numbers?: NUMBER ×27, number?: NUMBER) → NUMBER`

Складывает число с переданными слагаемыми. Выполняется для каждой подходящей цели.

- `numbers` — Вход. До 27 значений.

- `number` — Вход. Передайте по имени. По умолчанию — 0.

[`VARIABLE_SUM`](../../resources/LLM.txt#L6087)

### `Number.tan`

`Number.tan(num?: NUMBER) → NUMBER`

Вычисляет тангенс угла. Выполняется для каждой подходящей цели.

- `num` — Вход. Единицы — радианы. По умолчанию — 0.

[`VARIABLE_TAN`](../../resources/LLM.txt#L6251)

### `Number.voronoiNoise`

`Number.voronoiNoise(location: LOCATION, noiseKey?: NUMBER, noiseFrequency?: NUMBER, displacement?: NUMBER, cellValueOnly?: boolean) → NUMBER`

Вычисляет шум Вороного в точке. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `noiseKey` — Вход.

- `noiseFrequency` — Вход. По умолчанию — 0.01.

- `displacement` — Вход. По умолчанию — 4.

- `cellValueOnly` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`VARIABLE_VORONOI_NOISE`](../../resources/LLM.txt#L6384)

<a id="group-Particles"></a>

## Particles

### `Particles.circle`

`Particles.circle(particle: PARTICLE, location: LOCATION, vector: VECTOR, radius?: NUMBER, amount?: NUMBER, angle?: NUMBER, unit?: AngleUnit)`

Рисует окружность частиц. Выполняется для каждой подходящей цели.

- `particle` — Вход.

- `location` — Вход.

- `vector` — Вход.

- `radius` — Вход. По умолчанию — 0.5.

- `amount` — Вход. По умолчанию — 12.

- `angle` — Вход. По умолчанию — 0.5.

- `unit` — Передайте по имени. `AngleUnit.DEGREES` — Градусы. По умолчанию. `AngleUnit.RADIANS` — Радианы.

[`PLAYER_SHOW_CIRCLE_OF_PARTICLES`](../../resources/LLM.txt#L3404)

### `Particles.cube`

`Particles.cube(particle: PARTICLE, firstCorner: LOCATION, secondCorner: LOCATION, step?: NUMBER, shape?: ParticleCube)`

Рисует куб частиц. Выполняется для каждой подходящей цели.

- `particle` — Вход.

- `firstCorner` — Вход.

- `secondCorner` — Вход.

- `step` — Вход. По умолчанию — 0.5.

- `shape` — Передайте по имени. `ParticleCube.FILLED` — По умолчанию. `ParticleCube.FACES` `ParticleCube.EDGES`

[`PLAYER_SHOW_CUBE_OF_PARTICLES`](../../resources/LLM.txt#L3420)

### `Particles.line`

`Particles.line(particle: PARTICLE, startLocation: LOCATION, endLocation: LOCATION, number?: NUMBER, spacing?: ParticleSpacing)`

Рисует линию частиц между точками. Выполняется для каждой подходящей цели.

- `particle` — Вход.

- `startLocation` — Вход.

- `endLocation` — Вход.

- `number` — Вход. По умолчанию — 0.5.

- `spacing` — Передайте по имени. `ParticleSpacing.COUNT` — По умолчанию. `ParticleSpacing.DISTANCE`

[`PLAYER_SHOW_LINE_OF_PARTICLES`](../../resources/LLM.txt#L3372)

### `Particles.lineNearby`

`Particles.lineNearby(particle: PARTICLE, startLocation: LOCATION, endLocation: LOCATION)`

Показывает линию частиц игрокам в пределах 40 блоков. Выполняется для каждой подходящей цели.

- `particle` — Вход.

- `startLocation` — Вход.

- `endLocation` — Вход.

[`GAME_CREATE_PARTICLE_LINE`](../../resources/LLM.txt#L5269)

### `Particles.ray`

`Particles.ray(particle: PARTICLE, from: LOCATION, direction: VECTOR, steps?: NUMBER, spacing?: ParticleSpacing)`

Рисует луч частиц по направлению. Выполняется для каждой подходящей цели.

- `particle` — Вход.

- `from` — Вход.

- `direction` — Вход.

- `steps` — Вход. По умолчанию — 0.5.

- `spacing` — Передайте по имени. `ParticleSpacing.COUNT` `ParticleSpacing.DISTANCE`

[`PLAYER_SHOW_RAY_OF_PARTICLES`](../../resources/LLM.txt#L3388)

### `Particles.show`

`Particles.show(particle: PARTICLE, at: LOCATION ×18, count?: NUMBER, speed?: NUMBER, x?: NUMBER, y?: NUMBER, z?: NUMBER)`

Показывает частицы в указанной точке. Выполняется для каждой подходящей цели.

- `particle` — Вход.

- `at` — Вход. До 18 значений.

- `count` — Вход. Передайте по имени. Диапазон 1…10. По умолчанию — 1.

- `speed` — Вход. Передайте по имени. Диапазон 0…10. По умолчанию — 0.

- `x` — Вход. Передайте по имени. Диапазон 0…20. По умолчанию — 0.

- `y` — Вход. Передайте по имени.

- `z` — Вход. Передайте по имени.

[`PLAYER_SHOW_PARTICLE`](../../resources/LLM.txt#L3353)

### `Particles.showNearby`

`Particles.showNearby(particle: PARTICLE, at: LOCATION ×18, count?: NUMBER, speed?: NUMBER, x?: NUMBER, y?: NUMBER, z?: NUMBER)`

Показывает частицы игрокам в пределах 40 блоков. Выполняется для каждой подходящей цели.

- `particle` — Вход.

- `at` — Вход. До 18 значений.

- `count` — Вход. Передайте по имени. Диапазон 1…10. По умолчанию — 1.

- `speed` — Вход. Передайте по имени. Диапазон 0…10. По умолчанию — 0.

- `x` — Вход. Передайте по имени. Диапазон 0…20. По умолчанию — 0.

- `y` — Вход. Передайте по имени.

- `z` — Вход. Передайте по имени.

[`GAME_PLAY_PARTICLE_EFFECT`](../../resources/LLM.txt#L5253)

### `Particles.sphere`

`Particles.sphere(particle: PARTICLE, location: LOCATION, radius?: NUMBER, count?: NUMBER)`

Рисует сферу частиц. Выполняется для каждой подходящей цели.

- `particle` — Вход.

- `location` — Вход.

- `radius` — Вход. По умолчанию — 0.5.

- `count` — Вход. По умолчанию — 1200.

[`PLAYER_SHOW_SPHERE_OF_PARTICLES`](../../resources/LLM.txt#L3434)

<a id="group-Player"></a>

## Player

### `Player.actionBar`

`Player.actionBar(message: TEXT)`

Показывает строку над панелью быстрого доступа. Выполняется для каждой подходящей цели.

- `message` — Вход. Текст над панелью предметов у получателя.

[`PLAYER_ACTION_BAR`](../../resources/LLM.txt#L2824)

### `Player.addAir`

`Player.addAir(air?: NUMBER)`

Добавляет воздух к текущему запасу. Выполняется для каждой подходящей цели.

- `air` — Вход. Единицы — тики. По умолчанию — 0.

[`PLAYER_SET_AIR_REMAINING`](../../resources/LLM.txt#L3697) · `separator=0`

### `Player.addExhaustion`

`Player.addExhaustion(exhaustion?: NUMBER)`

Изменяет истощение. Выполняется для каждой подходящей цели.

- `exhaustion` — Вход. По умолчанию — 0.

[`PLAYER_SET_EXHAUSTION`](../../resources/LLM.txt#L3646) · `separator=0`

### `Player.addFoodLevel`

`Player.addFoodLevel(food?: NUMBER)`

Изменяет уровень голода. Выполняется для каждой подходящей цели.

- `food` — Вход. По умолчанию — 10.

[`PLAYER_SET_FOOD_LEVEL`](../../resources/LLM.txt#L3624) · `mode=0`

### `Player.addMaxHealth`

`Player.addMaxHealth(hp?: NUMBER)`

Изменяет верхнюю границу здоровья. Выполняется для каждой подходящей цели.

- `hp` — Вход. По умолчанию — 1.

[`PLAYER_SET_MAX_HEALTH`](../../resources/LLM.txt#L3657) · `mode=0`

### `Player.addSaturation`

`Player.addSaturation(saturation?: NUMBER)`

Изменяет насыщение. Выполняется для каждой подходящей цели.

- `saturation` — Вход. По умолчанию — 10.

[`PLAYER_SET_SATURATION_LEVEL`](../../resources/LLM.txt#L3635) · `mode=0`

### `Player.addXpLevels`

`Player.addXpLevels(xp?: NUMBER)`

Добавляет уровни опыта. Выполняется для каждой подходящей цели.

- `xp` — Вход. По умолчанию — 0.

[`PLAYER_SET_XP_LEVEL`](../../resources/LLM.txt#L3601) · `mode=0`

### `Player.addXpProgress`

`Player.addXpProgress(xp?: NUMBER)`

Изменяет прогресс до следующего уровня опыта. Выполняется для каждой подходящей цели.

- `xp` — Вход. Диапазон 0…100. По умолчанию — 0.

[`PLAYER_SET_XP_PROGRESS`](../../resources/LLM.txt#L3612) · `mode=0`

### `Player.bedLeave`

`Player.bedLeave()`

Завершает состояние сна. Выполняется для каждой подходящей цели.

[`PLAYER_BED_LEAVE`](../../resources/LLM.txt#L3526)

### `Player.blocking`

`Player.blocking()`

Проверяет, блокирует ли игрок атаку. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

[`IF_PLAYER_BLOCKING`](../../resources/LLM.txt#L7725)

### `Player.clearChat`

`Player.clearChat()`

Очищает видимый чат, отправляя 256 пустых строк каждому игроку. Выполняется для каждой подходящей цели.

[`PLAYER_CLEAR_CHAT`](../../resources/LLM.txt#L2779)

### `Player.damage`

`Player.damage(damage?: NUMBER)`

Наносит урон игроку. Выполняется для каждой подходящей цели.

- `damage` — Вход. По умолчанию — 0.

[`PLAYER_DAMAGE`](../../resources/LLM.txt#L3554)

### `Player.damageAnimation`

`Player.damageAnimation(style?: HurtAnimation)`

Проигрывает видимую анимацию урона. Выполняется для каждой подходящей цели.

- `style` — `HurtAnimation.NORMAL` — По умолчанию. `HurtAnimation.CRITICAL` `HurtAnimation.MAGIC_CRITICAL`

[`PLAYER_DAMAGE_ANIMATION`](../../resources/LLM.txt#L3545)

### `Player.dialogue`

`Player.dialogue(messages?: TEXT ×27, delay?: NUMBER)`

Отправляет последовательность реплик с паузами. Первая реплика отправляется сразу. Выполняется для каждой подходящей цели.

- `messages` — Вход. До 27 значений.

- `delay` — Вход. Передайте по имени. Единицы — тики. По умолчанию — 20.

[`PLAYER_DIALOGUE`](../../resources/LLM.txt#L2768)

### `Player.flying`

`Player.flying()`

Проверяет, находится ли игрок в полёте. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

[`IF_PLAYER_FLYING`](../../resources/LLM.txt#L7855)

### `Player.getItemCooldown`

`Player.getItemCooldown(item: ITEM) → NUMBER`

Записывает остаток задержки для типа предмета в тиках. Выполняется для каждой подходящей цели.

- `item` — Вход.

[`PLAYER_GET_ITEM_COOLDOWN`](../../resources/LLM.txt#L3068)

### `Player.giveItems`

`Player.giveItems(items?: ITEM ×36)`

Выдаёт предметы. Предметы, которые не помещаются, теряются. Выполняется для каждой подходящей цели.

- `items` — Вход. Каждый слот содержит предмет со своим количеством. Проверьте место в инвентаре. До 36 значений.

[`PLAYER_GIVE_ITEMS`](../../resources/LLM.txt#L2852)

### `Player.giveRandomItem`

`Player.giveRandomItem(items?: ITEM ×36)`

Выдаёт случайный предмет из переданных вариантов. Выполняется для каждой подходящей цели.

- `items` — Вход. До 36 значений.

[`PLAYER_GIVE_RANDOM_ITEM`](../../resources/LLM.txt#L2994)

### `Player.gliding`

`Player.gliding()`

Проверяет, планирует ли игрок на элитрах. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

[`IF_PLAYER_GLIDING`](../../resources/LLM.txt#L7841)

### `Player.handAnimation`

`Player.handAnimation(hand?: Hand)`

Проигрывает взмах руки. Выполняется для каждой подходящей цели.

- `hand` — `Hand.MAIN` — Основная рука. По умолчанию. `Hand.OFF` — Вторая рука.

[`PLAYER_HAND_ANIMATION`](../../resources/LLM.txt#L3531)

### `Player.hasGameMode`

`Player.hasGameMode(mode?: GameMode)`

Проверяет текущий режим игры. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `mode` — `GameMode.CREATIVE` — Творческий режим. По умолчанию. `GameMode.SURVIVAL` — Выживание. `GameMode.ADVENTURE` — Приключение. `GameMode.SPECTATOR` — Наблюдатель.

[`IF_PLAYER_GAMEMODE_EQUALS`](../../resources/LLM.txt#L7922)

### `Player.hasGoldTransaction`

`Player.hasGoldTransaction(key?: TEXT, creativecoins?: NUMBER)`

Проверяет сведения о транзакции с золотом. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `key` — Вход. Текст читается буквально.

- `creativecoins` — Вход.

[`IF_PLAYER_HAS_GOLD_TRANSACTION`](../../resources/LLM.txt#L7910)

### `Player.hasItemCooldown`

`Player.hasItemCooldown(item?: ITEM)`

Проверяет, действует ли ещё задержка на предмет. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `item` — Вход.

[`IF_PLAYER_HAS_ITEM_COOLDOWN`](../../resources/LLM.txt#L7771)

### `Player.hasItems`

`Player.hasItems(items?: ITEM ×36, match?: Match)`

Проверяет наличие указанных предметов в инвентаре. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `items` — Вход. До 36 значений.

- `match` — Передайте по имени. `Match.ANY` — По умолчанию. `Match.ALL`

[`IF_PLAYER_HAS_ITEM`](../../resources/LLM.txt#L7641)

### `Player.hasPermission`

`Player.hasPermission(permission?: PlotPermission)`

Проверяет права игрока на плоту. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `permission` — `PlotPermission.WHITELIST` — Белый список. По умолчанию. `PlotPermission.BUILD` — Строительство. `PlotPermission.EDIT_CODE` — Редактирование кода. `PlotPermission.FLY` — Полёт.

[`IF_PLAYER_HAS_PERMISSION`](../../resources/LLM.txt#L7932)

### `Player.hasResourcePack`

`Player.hasResourcePack()`

Проверяет состояние загрузки набора ресурсов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

[`IF_PLAYER_HAS_RESOURCE_PACK`](../../resources/LLM.txt#L7961)

### `Player.heal`

`Player.heal(hp?: NUMBER)`

Добавляет указанное количество здоровья до максимума. Выполняется для каждой подходящей цели.

- `hp` — Вход. По умолчанию — 0.

[`PLAYER_HEAL`](../../resources/LLM.txt#L3563) · `mode=0`

### `Player.heldSlotIn`

`Player.heldSlotIn(slots?: NUMBER ×9)`

Проверяет, входит ли активный слот в переданный набор. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `slots` — Вход. Диапазон 0…8. До 9 значений.

[`IF_PLAYER_SLOT_EQUALS`](../../resources/LLM.txt#L7819)

### `Player.holding`

`Player.holding(items?: ITEM ×27, ignoreAmount?: boolean, ignoreDurability?: boolean, ignoreName?: boolean, ignoreLore?: boolean, hand?: Hand, ignoreMetadata?: boolean, ignoreEnchantments?: boolean, ignoreMaterial?: boolean, ignoreFlags?: boolean)`

Проверяет предметы в выбранной руке. Достаточно совпадения с одним вариантом для проверяемого игрока. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `items` — Вход. До 27 значений.

- `ignoreAmount` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreDurability` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreName` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreLore` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `hand` — Передайте по имени. `Hand.ANY` — Любая рука. По умолчанию. `Hand.MAIN` — Основная рука. `Hand.OFF` — Вторая рука. `Hand.BOTH` — Обе руки с тем же предметом.

- `ignoreMetadata` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreEnchantments` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreMaterial` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreFlags` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_PLAYER_HOLDING_ITEM`](../../resources/LLM.txt#L7620)

### `Player.isInWater`

`Player.isInWater()`

Проверяет, находится ли игрок в воде. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

[`IF_PLAYER_SWIMMING`](../../resources/LLM.txt#L7862)

### `Player.kick`

`Player.kick()`

Удаляет игрока с плота. Выполняется для каждой подходящей цели.

[`PLAYER_KICK`](../../resources/LLM.txt#L3318)

### `Player.launchForward`

`Player.launchForward(multiplier?: NUMBER)`

Толкает игрока вдоль направления взгляда. Выполняется для каждой подходящей цели.

- `multiplier` — Вход. По умолчанию — 0.

[`PLAYER_LAUNCH_FORWARD`](../../resources/LLM.txt#L3273)

### `Player.launchToward`

`Player.launchToward(location: LOCATION)`

Толкает игрока к локации или по заданным компонентам направления. Выполняется для каждой подходящей цели.

- `location` — Вход.

[`PLAYER_LAUNCH_TOLOC`](../../resources/LLM.txt#L3297)

### `Player.launchUp`

`Player.launchUp(multiplier?: NUMBER)`

Подбрасывает игрока вверх. Выполняется для каждой подходящей цели.

- `multiplier` — Вход. По умолчанию — 0.

[`PLAYER_LAUNCH_UPWARDS`](../../resources/LLM.txt#L3263)

### `Player.lay`

`Player.lay(location: LOCATION, onlySelf?: boolean)`

Укладывает игрока в кровать. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `onlySelf` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`PLAYER_LAY`](../../resources/LLM.txt#L3514)

### `Player.lookAt`

`Player.lookAt(location: LOCATION)`

Поворачивает взгляд игрока в сторону указанной локации. Выполняется для каждой подходящей цели.

- `location` — Вход.

[`PLAYER_TURN_TO_THE_LOCATION`](../../resources/LLM.txt#L3228)

### `Player.lookingAt`

`Player.lookingAt(blocks?: ITEM ×9, locations?: LOCATION ×9, distance?: NUMBER, ignoreVariant?: boolean)`

Проверяет, на какой блок смотрит игрок. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `blocks` — Вход. Передайте по имени. До 9 значений.

- `locations` — Вход. Передайте по имени. До 9 значений.

- `distance` — Вход. Передайте по имени. По умолчанию — 5.

- `ignoreVariant` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_PLAYER_LOOKING_AT`](../../resources/LLM.txt#L7654)

### `Player.message`

`Player.message(parts?: TEXT ×27, separator?: Separator)`

Отправляет строку в чат выбранным игрокам. Части склеиваются без пробела, если не задать separator. После 1024 символов текст обрезается. Выполняется для каждой подходящей цели.

- `parts` — Вход. Части одного сообщения. Чтобы отделить число от текста, добавьте пробел в текст или выберите Separator.SPACE. До 27 значений.

- `separator` — Передайте по имени. `Separator.NONE` — Без разделителя. По умолчанию. `Separator.SPACE` — Пробел. `Separator.NEW_LINE` — Перевод строки.

[`PLAYER_MESSAGE`](../../resources/LLM.txt#L2744)

### `Player.messageComponents`

`Player.messageComponents(components?: COMPONENT ×27, separator?: Separator)`

Отправляет сообщение с форматированием, наведением и действиями по клику. Выполняется для каждой подходящей цели.

- `components` — Вход. До 27 значений.

- `separator` — Передайте по имени. `Separator.NONE` — Без разделителя. По умолчанию. `Separator.SPACE` — Пробел. `Separator.NEW_LINE` — Перевод строки.

[`PLAYER_SEND_TEXT_COMPONENT`](../../resources/LLM.txt#L2756)

### `Player.moveToPlot`

`Player.moveToPlot(id: TEXT)`

Отправляет игрока на другой плот. Выполняется для каждой подходящей цели.

- `id` — Вход.

[`PLAYER_MOVE_TO_ANOTHER_PLOT`](../../resources/LLM.txt#L3326)

### `Player.nameEquals`

`Player.nameEquals(name?: TEXT ×36, ignoreCase?: boolean)`

Сравнивает имена игроков. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `name` — Вход. До 36 значений.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_PLAYER_NAME_EQUALS`](../../resources/LLM.txt#L7714)

### `Player.near`

`Player.near(locations?: LOCATION ×27, range?: NUMBER)`

Проверяет расстояние игрока до заданных точек. Проверяется первая цель. При пустой выборке условие даёт `true`.

- `locations` — Вход. До 27 значений.

- `range` — Вход. Передайте по имени. По умолчанию — 5.

[`IF_PLAYER_NEAR`](../../resources/LLM.txt#L7683)

### `Player.openBook`

`Player.openBook(texts?: TEXT ×27)`

Открывает книгу. Каждый переданный текст становится отдельной страницей. Выполняется для каждой подходящей цели.

- `texts` — Вход. До 27 значений.

[`PLAYER_OPEN_BOOK`](../../resources/LLM.txt#L2842)

### `Player.openLinkBook`

`Player.openLinkBook(link?: TEXT)`

Открывает книгу со ссылкой. Выполняется для каждой подходящей цели.

- `link` — Вход.

[`PLAYER_OPEN_LINK_BOOK`](../../resources/LLM.txt#L2833)

### `Player.randomTeleport`

`Player.randomTeleport(locations: LOCATION ×36, mode?: TeleportMode)`

Переносит игрока в случайную точку из переданных. Выполняется для каждой подходящей цели.

- `locations` — Вход. До 36 значений.

- `mode` — Передайте по имени. `TeleportMode.POSITION_AND_VIEW` — Позиция и углы взгляда. По умолчанию. `TeleportMode.POSITION_ONLY` — Только позиция. `TeleportMode.VIEW_ONLY` — Только взгляд.

[`PLAYER_RANDOM_TELEPORT`](../../resources/LLM.txt#L3238)

### `Player.removeItems`

`Player.removeItems(items?: ITEM ×36)`

Удаляет указанные предметы из инвентаря. Выполняется для каждой подходящей цели.

- `items` — Вход. До 36 значений.

[`PLAYER_REMOVE_ITEMS`](../../resources/LLM.txt#L2951)

### `Player.rideEntity`

`Player.rideEntity(name: TEXT)`

Сажает игрока на сущность. Выполняется для каждой подходящей цели.

- `name` — Вход.

[`PLAYER_RIDE_ENTITY`](../../resources/LLM.txt#L3307)

### `Player.setAirMaximum`

`Player.setAirMaximum(air?: NUMBER)`

Задаёт максимальный запас воздуха. Выполняется для каждой подходящей цели.

- `air` — Вход. Единицы — тики. По умолчанию — 0.

[`PLAYER_SET_AIR_MAXIMUM`](../../resources/LLM.txt#L3706)

### `Player.setAirRemaining`

`Player.setAirRemaining(air?: NUMBER)`

Задаёт остаток воздуха. Выполняется для каждой подходящей цели.

- `air` — Вход. Единицы — тики. По умолчанию — 0.

[`PLAYER_SET_AIR_REMAINING`](../../resources/LLM.txt#L3697) · `separator=1`

### `Player.setArmor`

`Player.setArmor(helmet?: ITEM, chestplate?: ITEM, leggings?: ITEM, boots?: ITEM, emptySlots?: EmptySlots)`

Помещает предметы в слоты брони. Параметр emptySlots управляет пропущенными слотами. Выполняется для каждой подходящей цели.

- `helmet` — Вход. Передайте по имени.

- `chestplate` — Вход. Передайте по имени.

- `leggings` — Вход. Передайте по имени.

- `boots` — Вход. Передайте по имени.

- `emptySlots` — Передайте по имени. `EmptySlots.CLEAR` — Очистить пропущенные слоты. По умолчанию. `EmptySlots.KEEP` — Сохранить пропущенные слоты.

[`PLAYER_SET_ARMOR`](../../resources/LLM.txt#L2909)

### `Player.setCompassTarget`

`Player.setCompassTarget(location: LOCATION)`

Задаёт точку, на которую указывает компас. Выполняется для каждой подходящей цели.

- `location` — Вход.

[`PLAYER_SET_COMPASS_TARGET`](../../resources/LLM.txt#L3715)

### `Player.setDropItemsOnDeath`

`Player.setDropItemsOnDeath(enabled?: boolean)`

Управляет выпадением предметов при смерти. Выполняется для каждой подходящей цели.

- `enabled` — `false` — Выключить. По умолчанию. `true` — Включить.

[`PLAYER_SET_DEATH_DROPS`](../../resources/LLM.txt#L3461)

### `Player.setExhaustion`

`Player.setExhaustion(exhaustion?: NUMBER)`

Задаёт истощение. Выполняется для каждой подходящей цели.

- `exhaustion` — Вход. По умолчанию — 0.

[`PLAYER_SET_EXHAUSTION`](../../resources/LLM.txt#L3646) · `separator=1`

### `Player.setFlightSpeed`

`Player.setFlightSpeed(speed?: NUMBER)`

Меняет скорость полёта. Выполняется для каждой подходящей цели.

- `speed` — Вход. Диапазон 0…1000. По умолчанию — 100.

[`PLAYER_SET_FLIGHT_SPEED`](../../resources/LLM.txt#L3678)

### `Player.setFoodLevel`

`Player.setFoodLevel(food?: NUMBER)`

Задаёт уровень голода. Выполняется для каждой подходящей цели.

- `food` — Вход. По умолчанию — 10.

[`PLAYER_SET_FOOD_LEVEL`](../../resources/LLM.txt#L3624) · `mode=1`

### `Player.setGameMode`

`Player.setGameMode(mode?: GameMode)`

Меняет режим игры. Если режим опущен, выбирается творческий. Выполняется для каждой подходящей цели.

- `mode` — `GameMode.CREATIVE` — Творческий режим. По умолчанию. `GameMode.SURVIVAL` — Выживание. `GameMode.ADVENTURE` — Приключение. `GameMode.SPECTATOR` — Наблюдатель.

[`PLAYER_SET_GAMEMODE`](../../resources/LLM.txt#L3452)

### `Player.setHand`

`Player.setHand(item?: ITEM, hand?: Hand)`

Кладёт предмет в основную или вторую руку. Выполняется для каждой подходящей цели.

- `item` — Вход.

- `hand` — `Hand.MAIN` — Основная рука. По умолчанию. `Hand.OFF` — Вторая рука.

[`PLAYER_SET_ITEM_IN_HAND`](../../resources/LLM.txt#L2935)

### `Player.setHealth`

`Player.setHealth(hp?: NUMBER)`

Устанавливает указанное количество здоровья. Выполняется для каждой подходящей цели.

- `hp` — Вход. По умолчанию — 0.

[`PLAYER_HEAL`](../../resources/LLM.txt#L3563) · `mode=1`

### `Player.setHeldSlot`

`Player.setHeldSlot(slot?: NUMBER)`

Переключает активный слот панели быстрого доступа. Выполняется для каждой подходящей цели.

- `slot` — Вход. Диапазон 0…8. По умолчанию — 0.

[`PLAYER_SET_SLOT`](../../resources/LLM.txt#L2985)

### `Player.setItemCooldown`

`Player.setItemCooldown(item: ITEM, ticks?: NUMBER)`

Задаёт задержку использования типа предмета в тиках. Выполняется для каждой подходящей цели.

- `item` — Вход.

- `ticks` — Вход. Единицы — тики. По умолчанию — 0.

[`PLAYER_SET_ITEM_COOLDOWN`](../../resources/LLM.txt#L3023)

### `Player.setMaxHealth`

`Player.setMaxHealth(hp?: NUMBER)`

Задаёт верхнюю границу здоровья. Выполняется для каждой подходящей цели.

- `hp` — Вход. По умолчанию — 1.

[`PLAYER_SET_MAX_HEALTH`](../../resources/LLM.txt#L3657) · `mode=1`

### `Player.setOnFire`

`Player.setOnFire(ticks?: NUMBER)`

Поджигает игрока на указанное время. Выполняется для каждой подходящей цели.

- `ticks` — Вход. Единицы — тики. По умолчанию — 20.

[`PLAYER_SET_ON_FIRE`](../../resources/LLM.txt#L3669)

### `Player.setResourcePack`

`Player.setResourcePack(link?: TEXT)`

Просит клиент загрузить набор ресурсов. Выполняется для каждой подходящей цели.

- `link` — Вход.

[`PLAYER_SET_RESOURCEPACK`](../../resources/LLM.txt#L3502)

### `Player.setSaturationLevel`

`Player.setSaturationLevel(saturation?: NUMBER)`

Задаёт насыщение. Выполняется для каждой подходящей цели.

- `saturation` — Вход. По умолчанию — 10.

[`PLAYER_SET_SATURATION_LEVEL`](../../resources/LLM.txt#L3635) · `mode=1`

### `Player.setVelocity`

`Player.setVelocity(x?: NUMBER, y?: NUMBER, z?: NUMBER)`

Задаёт скорость игрока по трём осям. Выполняется для каждой подходящей цели.

- `x` — Вход. По умолчанию — 0.

- `y` — Вход. По умолчанию — 0.

- `z` — Вход. По умолчанию — 0.

[`PLAYER_LAUNCH_TOWARD`](../../resources/LLM.txt#L3283)

### `Player.setVisible`

`Player.setVisible(visible?: boolean)`

Меняет видимость игрока. Выполняется для каждой подходящей цели.

- `visible` — `false` — Выключить. По умолчанию. `true` — Включить.

[`PLAYER_VISIBILITY`](../../resources/LLM.txt#L3814)

### `Player.setWalkSpeed`

`Player.setWalkSpeed(speed?: NUMBER)`

Меняет скорость ходьбы. Выполняется для каждой подходящей цели.

- `speed` — Вход. Диапазон 0…1000. По умолчанию — 200.

[`PLAYER_SET_WALK_SPEED`](../../resources/LLM.txt#L3687)

### `Player.setXpLevel`

`Player.setXpLevel(xp?: NUMBER)`

Задаёт уровень опыта. Выполняется для каждой подходящей цели.

- `xp` — Вход. По умолчанию — 0.

[`PLAYER_SET_XP_LEVEL`](../../resources/LLM.txt#L3601) · `mode=1`

### `Player.setXpProgress`

`Player.setXpProgress(xp?: NUMBER)`

Задаёт прогресс до следующего уровня опыта. Выполняется для каждой подходящей цели.

- `xp` — Вход. Диапазон 0…100. По умолчанию — 0.

[`PLAYER_SET_XP_PROGRESS`](../../resources/LLM.txt#L3612) · `mode=1`

### `Player.showSneaking`

`Player.showSneaking(enabled?: boolean)`

Меняет отображение позы приседания. Выполняется для каждой подходящей цели.

- `enabled` — `true` — Включить. По умолчанию. `false` — Выключить.

[`PLAYER_SET_SNEAK`](../../resources/LLM.txt#L3538)

### `Player.sneaking`

`Player.sneaking()`

Проверяет, присели ли игроки в выборке. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

[`IF_PLAYER_SNEAKING`](../../resources/LLM.txt#L7613)

### `Player.sprinting`

`Player.sprinting()`

Проверяет, бежит ли игрок. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

[`IF_PLAYER_SPRINTING`](../../resources/LLM.txt#L7848)

### `Player.standingOn`

`Player.standingOn(blocks?: ITEM ×18, locations?: LOCATION ×18, ignoreVariant?: boolean)`

Проверяет блок под ногами игрока. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `blocks` — Вход. Передайте по имени. До 18 значений.

- `locations` — Вход. Передайте по имени. До 18 значений.

- `ignoreVariant` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_PLAYER_STANDING_ON`](../../resources/LLM.txt#L7669)

### `Player.startFlying`

`Player.startFlying()`

Разрешает полёт и переводит игрока в состояние полёта. Выполняется для каждой подходящей цели.

[`PLAYER_SET_FLIGHT`](../../resources/LLM.txt#L3444) · `fly=0`

### `Player.stopFlying`

`Player.stopFlying(allowRestart?: boolean)`

Прекращает полёт. allowRestart управляет возможностью снова взлететь. Выполняется для каждой подходящей цели.

- `allowRestart` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`PLAYER_SET_FLIGHT`](../../resources/LLM.txt#L3444) · `fly=1`

### `Player.teleport`

`Player.teleport(location: LOCATION, mode?: TeleportMode)`

Переносит игрока в указанную локацию. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `mode` — Передайте по имени. `TeleportMode.POSITION_AND_VIEW` — Позиция и углы взгляда. По умолчанию. `TeleportMode.POSITION_ONLY` — Только позиция. `TeleportMode.VIEW_ONLY` — Только взгляд.

[`PLAYER_TELEPORT`](../../resources/LLM.txt#L3215)

### `Player.teleportSequence`

`Player.teleportSequence(locations: LOCATION ×27, delay?: NUMBER, mode?: TeleportMode)`

Последовательно перемещает игрока по указанным точкам. Выполняется для каждой подходящей цели.

- `locations` — Вход. До 27 значений.

- `delay` — Вход. Передайте по имени. Единицы — тики. По умолчанию — 20.

- `mode` — Передайте по имени. `TeleportMode.POSITION_AND_VIEW` — Позиция и углы взгляда. По умолчанию. `TeleportMode.POSITION_ONLY` — Только позиция. `TeleportMode.VIEW_ONLY` — Только взгляд.

[`PLAYER_TELEPORT_SEQUENCE`](../../resources/LLM.txt#L3249)

### `Player.title`

`Player.title(title?: TEXT, subtitle?: TEXT, duration?: NUMBER, fadein?: NUMBER, fadeout?: NUMBER)`

Показывает заголовок и подзаголовок в центре экрана. Выполняется для каждой подходящей цели.

- `title` — Вход. По умолчанию — пустое значение.

- `subtitle` — Вход. По умолчанию — пустое значение.

- `duration` — Вход. Единицы — тики. По умолчанию — 30.

- `fadein` — Вход. Единицы — тики. По умолчанию — 5.

- `fadeout` — Вход. Единицы — тики. По умолчанию — 5.

[`PLAYER_TITLE`](../../resources/LLM.txt#L2811)

### `Player.tryGoldTransaction`

`Player.tryGoldTransaction(name?: TEXT, displayName?: TEXT, creativecoins?: NUMBER, remember?: boolean)`

Предлагает игроку транзакцию с золотом. Выполняется для каждой подходящей цели.

- `name` — Вход.

- `displayName` — Вход.

- `creativecoins` — Вход. По умолчанию — 0.

- `remember` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

[`PLAYER_TRY_GOLD_TRANSACTION`](../../resources/LLM.txt#L3722)

### `Player.voted`

`Player.voted()`

Проверяет голосование игрока. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

[`IF_PLAYER_VOTED`](../../resources/LLM.txt#L7869)

### `Player.wearing`

`Player.wearing(items?: ITEM ×27, ignoreAmount?: boolean, ignoreDurability?: boolean, ignoreName?: boolean, ignoreLore?: boolean, ignoreMetadata?: boolean, ignoreEnchantments?: boolean, ignoreMaterial?: boolean, ignoreFlags?: boolean)`

Сверяет предметы в слотах брони. Проверяется первая цель. При пустой выборке условие даёт `true`.

- `items` — Вход. До 27 значений.

- `ignoreAmount` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreDurability` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreName` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreLore` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreMetadata` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreEnchantments` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreMaterial` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreFlags` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_PLAYER_WEARING`](../../resources/LLM.txt#L7694)

<a id="group-Scoreboard"></a>

## Scoreboard

### `Scoreboard.create`

`Scoreboard.create(name: TEXT, displayName?: TEXT)`

Создаёт таблицу счёта с заданным именем. Выполняется для каждой подходящей цели.

- `name` — Вход.

- `displayName` — Вход.

[`GAME_CREATE_SCOREBOARD`](../../resources/LLM.txt#L5302)

### `Scoreboard.hide`

`Scoreboard.hide()`

Скрывает таблицу счёта для игрока. Выполняется для каждой подходящей цели.

[`PLAYER_HIDE_SCOREBOARD`](../../resources/LLM.txt#L3481)

### `Scoreboard.remove`

`Scoreboard.remove(name?: TEXT)`

Удаляет таблицу счёта плота. Выполняется для каждой подходящей цели.

- `name` — Вход.

[`GAME_REMOVE_SCOREBOARD`](../../resources/LLM.txt#L5314)

### `Scoreboard.removeScore`

`Scoreboard.removeScore(name?: TEXT, tag?: TEXT, score?: NUMBER)`

Удаляет строку из таблицы. Выполняется для каждой подходящей цели.

- `name` — Вход.

- `tag` — Вход.

- `score` — Вход. По умолчанию — 0.

[`GAME_REMOVE_SCOREBOARD_SCORE`](../../resources/LLM.txt#L5335)

### `Scoreboard.setDisplayName`

`Scoreboard.setDisplayName(name: TEXT, displayName: TEXT)`

Меняет видимый заголовок таблицы. Выполняется для каждой подходящей цели.

- `name` — Вход.

- `displayName` — Вход.

[`GAME_SET_SCOREBOARD_DISPLAY_NAME`](../../resources/LLM.txt#L5344)

### `Scoreboard.setScore`

`Scoreboard.setScore(name?: TEXT, tag: TEXT, score?: NUMBER)`

Устанавливает число у строки таблицы. Выполняется для каждой подходящей цели.

- `name` — Вход.

- `tag` — Вход.

- `score` — Вход. По умолчанию — 0.

[`GAME_SET_SCOREBOARD_SCORE`](../../resources/LLM.txt#L5321)

### `Scoreboard.show`

`Scoreboard.show(name: TEXT)`

Показывает игроку таблицу счёта. Выполняется для каждой подходящей цели.

- `name` — Вход.

[`PLAYER_SHOW_SCOREBOARD`](../../resources/LLM.txt#L3471)

<a id="group-Select"></a>

## Select

### `Select.addAllEntities`

`Select.addAllEntities()`

Добавляет к выборке все сущности, кроме игроков. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

[`SELECT_ADD_ALL_ENTITIES`](../../resources/LLM.txt#L4316)

### `Select.addAllMobs`

`Select.addAllMobs()`

Добавляет всех мобов к текущей выборке. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

[`SELECT_ADD_ALL_MOBS`](../../resources/LLM.txt#L4309)

### `Select.addAllPlayers`

`Select.addAllPlayers()`

Добавляет всех играющих на плоту к текущей выборке. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

[`SELECT_ADD_ALL_PLAYERS`](../../resources/LLM.txt#L4304)

### `Select.addEntitiesWhere`

`Select.addEntitiesWhere(condition: CONDITION)`

Добавляет сущностей, которые проходят проверку. Игроки исключаются из кандидатов. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

- `condition` — Проверяется отдельно для каждого кандидата.

[`SELECT_ADD_ENTITIES_BY_CONDITION`](../../resources/LLM.txt#L4342)

### `Select.addLastSpawnedEntity`

`Select.addLastSpawnedEntity()`

Добавляет последнюю живую сущность к текущей выборке. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

[`SELECT_ADD_LAST_SPAWNED_ENTITY`](../../resources/LLM.txt#L4321)

### `Select.addLastSpawnedMob`

`Select.addLastSpawnedMob()`

Добавляет последнюю сущность любого вида к текущей выборке. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

[`SELECT_ADD_LAST_SPAWNED_MOB`](../../resources/LLM.txt#L4328)

### `Select.addMobsWhere`

`Select.addMobsWhere(condition: CONDITION)`

Добавляет мобов, каждый из которых проходит условие. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

- `condition` — Проверяется отдельно для каждого кандидата.

[`SELECT_ADD_MOBS_BY_CONDITION`](../../resources/LLM.txt#L4335)

### `Select.addPlayersWhere`

`Select.addPlayersWhere(condition: CONDITION)`

Добавляет игроков, каждый из которых проходит условие. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

- `condition` — Проверяется отдельно для каждого кандидата.

[`SELECT_ADD_PLAYERS_BY_CONDITION`](../../resources/LLM.txt#L4349)

### `Select.addRandomEntity`

`Select.addRandomEntity()`

Добавляет случайную сущность к выборке. Игроки исключаются из кандидатов. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

[`SELECT_ADD_RANDOM_ENTITY`](../../resources/LLM.txt#L4299)

### `Select.addRandomMob`

`Select.addRandomMob()`

Добавляет случайного моба к текущей выборке. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

[`SELECT_ADD_RANDOM_MOB`](../../resources/LLM.txt#L4292)

### `Select.addRandomPlayer`

`Select.addRandomPlayer()`

Добавляет случайного игрока к текущей выборке. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

[`SELECT_ADD_RANDOM_PLAYER`](../../resources/LLM.txt#L4285)

### `Select.allEntities`

`Select.allEntities()`

Выбирает все сущности плота, кроме игроков. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

[`SELECT_ALL_ENTITIES`](../../resources/LLM.txt#L4242)

### `Select.allMobs`

`Select.allMobs(condition?: CONDITION)`

Выбирает всех мобов, если передано условие. Само условие не проверяется. Без него выборка пуста. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

- `condition` — Переданное условие включает выбор всех мобов. Само условие для кандидатов не вычисляется.

[`SELECT_ALL_MOBS`](../../resources/LLM.txt#L4234)

### `Select.allPlayers`

`Select.allPlayers()`

Выбирает всех играющих на плоту. Если внутри блока увеличить общий счётчик, прибавка сработает по разу за каждого игрока. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

[`SELECT_ALL_PLAYERS`](../../resources/LLM.txt#L4229)

### `Select.byUuid`

`Select.byUuid(texts?: TEXT ×27)`

Выбирает по UUID или точному имени. Читает входы по первой цели. При пустом входе выборка остаётся пустой. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

- `texts` — Вход. До 27 значений.

[`SELECT_BY_UUID`](../../resources/LLM.txt#L4197)

### `Select.countEntitiesWhere`

`Select.countEntitiesWhere(condition: CONDITION) → NUMBER`

Считает сущности без игроков, прошедшие проверку. Присвойте результат постоянному адресу. Обнуление выполняется для каждой исходной цели. При пустом входе адрес остаётся без изменений. При непустом входе и отсутствии совпадений результат равен нулю. Внешняя выборка сохраняется.

- `condition` — Проверяется отдельно для каждого кандидата.

[`SELECT_ENTITIES_BY_CONDITION`](../../resources/LLM.txt#L4278)

### `Select.countMobsWhere`

`Select.countMobsWhere(condition: CONDITION) → NUMBER`

Считает мобов, прошедших проверку. Присвойте результат постоянному адресу. Обнуление выполняется для каждой исходной цели. При пустом входе адрес остаётся без изменений. При непустом входе и отсутствии совпадений результат равен нулю. Внешняя выборка сохраняется.

- `condition` — Проверяется отдельно для каждого кандидата.

[`SELECT_MOBS_BY_CONDITION`](../../resources/LLM.txt#L4271)

### `Select.countPlayersWhere`

`Select.countPlayersWhere(condition: CONDITION) → NUMBER`

Считает игроков, прошедших проверку. Присвойте результат постоянному адресу. Обнуление выполняется для каждой исходной цели. При пустом входе адрес остаётся без изменений. При непустом входе и отсутствии совпадений результат равен нулю. Внешняя выборка сохраняется.

- `condition` — Проверяется отдельно для каждого кандидата.

[`SELECT_PLAYERS_BY_CONDITION`](../../resources/LLM.txt#L4263)

### `Select.defaultEntity`

`Select.defaultEntity()`

Выбирает сущность события или последнюю созданную сущность в зависимости от контекста. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

[`SELECT_DEFAULT_ENTITY`](../../resources/LLM.txt#L4189)

### `Select.defaultPlayer`

`Select.defaultPlayer()`

Возвращает в выборку игрока события. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

[`SELECT_DEFAULT_PLAYER`](../../resources/LLM.txt#L4182)

### `Select.entitiesWhere`

`Select.entitiesWhere(condition: CONDITION)`

Выбирает сущностей, кроме игроков. Условие проверяется для каждой сущности. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

- `condition` — Проверяется отдельно для каждого кандидата.

[`SELECT_ENTITIES_BY_CONDITION`](../../resources/LLM.txt#L4278)

### `Select.filter`

`Select.filter(condition: CONDITION)`

Оставляет текущие цели, которые проходят условие. Порядок целей сохраняется. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

- `condition` — Проверяется отдельно для каждого кандидата.

[`SELECT_FILTER_SELECTION_BY_CONDITION`](../../resources/LLM.txt#L4356)

### `Select.filterByDistance`

`Select.filterByDistance(center?: LOCATION, radius?: NUMBER, limit?: NUMBER, ignoreY?: boolean, order?: DistanceOrder)`

Оставляет цели внутри радиуса, сортирует по расстоянию и учитывает предел числа целей. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

- `center` — Вход.

- `radius` — Вход.

- `limit` — Вход.

- `ignoreY` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `order` — Передайте по имени. `DistanceOrder.NEAREST` — Сначала ближайшие. По умолчанию. `DistanceOrder.FARTHEST` — Сначала дальние.

[`SELECT_FILTER_BY_DISTANCE`](../../resources/LLM.txt#L4385)

### `Select.filterByRay`

`Select.filterByRay(start?: LOCATION, length?: NUMBER, width?: NUMBER, limit?: NUMBER, stopAtBlocks?: boolean, ignorePassable?: boolean, ignoreFluids?: boolean) → LOCATION`

Оставляет пересечённые лучом цели от ближних к дальним. Начало луча читается по первой текущей цели. Можно записать конец луча. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка. При некоторых входах запись пропускается.

- `start` — Вход.

- `length` — Вход.

- `width` — Вход. Передайте по имени.

- `limit` — Вход. Передайте по имени.

- `stopAtBlocks` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

- `ignorePassable` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreFluids` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`SELECT_FILTER_BY_RAY_TRACE`](../../resources/LLM.txt#L4401)

### `Select.filterRandomly`

`Select.filterRandomly(count?: NUMBER)`

Оставляет заданное число случайных текущих целей, сохраняя их исходный порядок. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

- `count` — Вход.

[`SELECT_FILTER_SELECTION_RANDOMLY`](../../resources/LLM.txt#L4365)

### `Select.fromEvent`

`Select.fromEvent(role?: EventRole)`

Выбирает участника текущего события. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

- `role` — `EventRole.DEFAULT` — По умолчанию. `EventRole.ENTITY` `EventRole.KILLER` `EventRole.DAMAGER` `EventRole.SHOOTER` `EventRole.PROJECTILE` `EventRole.VICTIM`

[`SELECT_FROM_ACTIVATOR`](../../resources/LLM.txt#L4172)

### `Select.invert`

`Select.invert(targets?: SelectionKind)`

Выбирает цели указанного вида, которых нет в текущей выборке. Пустая выборка остаётся пустой. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

- `targets` — `SelectionKind.PLAYERS` — Игроки. По умолчанию. `SelectionKind.MOBS` — Мобы. `SelectionKind.NON_PLAYERS` — Сущности кроме игроков.

[`SELECT_FILTER_INVERT_SELECTION`](../../resources/LLM.txt#L4375)

### `Select.lastSpawnedEntity`

`Select.lastSpawnedEntity()`

Выбирает последнюю живую сущность. Предметы, визуализаторы и снаряды пропускаются. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

[`SELECT_LAST_SPAWNED_ENTITY`](../../resources/LLM.txt#L4255)

### `Select.lastSpawnedMob`

`Select.lastSpawnedMob()`

Выбирает последнюю сущность любого вида, включая предметы и визуализаторы. Вход игрока также может обновить этот указатель. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

[`SELECT_LAST_SPAWNED_MOB`](../../resources/LLM.txt#L4247)

### `Select.mobsWhere`

`Select.mobsWhere(condition: CONDITION)`

Выбирает мобов, каждый из которых проходит указанное условие. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

- `condition` — Проверяется отдельно для каждого кандидата.

[`SELECT_MOBS_BY_CONDITION`](../../resources/LLM.txt#L4271)

### `Select.playersWhere`

`Select.playersWhere(condition: CONDITION)`

Выбирает игроков, каждый из которых проходит указанное условие. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

- `condition` — Проверяется отдельно для каждого кандидата.

[`SELECT_PLAYERS_BY_CONDITION`](../../resources/LLM.txt#L4263)

### `Select.randomEntity`

`Select.randomEntity()`

Заменяет выборку одной случайной сущностью среди целей, которые не являются игроками. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

[`SELECT_RANDOM_ENTITY`](../../resources/LLM.txt#L4222)

### `Select.randomMob`

`Select.randomMob()`

Заменяет выборку одним случайным мобом. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

[`SELECT_RANDOM_MOB`](../../resources/LLM.txt#L4215)

### `Select.randomPlayer`

`Select.randomPlayer()`

Выбирает одного случайного игрока плота. Если игроков нет, выборка пуста. Вызов с `{ … }` ограничивает выборку телом блока. После него восстанавливается внешняя выборка.

[`SELECT_RANDOM_PLAYER`](../../resources/LLM.txt#L4208)

<a id="group-Set"></a>

## Set

### `Set.add`

`Set.add(set?: SET [изменяется], values?: ANY ×27)`

Добавляет элементы в множество. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `set` — Читаемый и изменяемый адрес.

- `values` — Вход. До 27 значений.

[`SET_ADD`](../../resources/LLM.txt#L7208)

### `Set.contains`

`Set.contains(set?: SET, value?: ANY)`

Проверяет наличие элемента во множестве. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `set` — Вход.

- `value` — Вход.

[`IF_VARIABLE_SET_CONTAINS`](../../resources/LLM.txt#L7567)

### `Set.copy`

`Set.copy(inputSet?: SET) → SET`

Записывает копию множества в выходной адрес. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

- `inputSet` — Вход.

[`SET_COPY`](../../resources/LLM.txt#L7234)

### `Set.debugText`

`Set.debugText(set?: SET) → TEXT`

Записывает текстовое представление множества. Выполняется для каждой подходящей цели.

- `set` — Вход.

[`SET_TO_STRING`](../../resources/LLM.txt#L7286)

### `Set.difference`

`Set.difference(mainSet?: SET [изменяется], otherSet?: SET)`

Удаляет из исходного множества элементы других множеств. Выполняется для каждой подходящей цели.

- `mainSet` — Читаемый и изменяемый адрес. При некоторых входах запись пропускается.

- `otherSet` — Вход.

[`SET_DIFFERENCE`](../../resources/LLM.txt#L7265)

### `Set.fromValues`

`Set.fromValues(values?: ANY ×27) → SET`

Создаёт или заменяет множество указанными значениями. Выполняется для каждой подходящей цели.

- `values` — Вход. До 27 значений.

[`SET_CREATE_OR_CLEAR`](../../resources/LLM.txt#L7197)

### `Set.intersect`

`Set.intersect(mainSet?: SET [изменяется], otherSet?: SET)`

Оставляет в исходном множестве общие элементы. Выполняется для каждой подходящей цели.

- `mainSet` — Читаемый и изменяемый адрес. При некоторых входах запись пропускается.

- `otherSet` — Вход.

[`SET_INTERSECT`](../../resources/LLM.txt#L7255)

### `Set.remove`

`Set.remove(set?: SET [изменяется], values?: ANY ×27)`

Удаляет элементы из множества. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `set` — Читаемый и изменяемый адрес. При некоторых входах запись пропускается.

- `values` — Вход. До 27 значений.

[`SET_REMOVE`](../../resources/LLM.txt#L7218)

### `Set.size`

`Set.size(set?: SET) → NUMBER`

Записывает число элементов множества. Выполняется для каждой подходящей цели. При промахе записывает 0.

- `set` — Вход.

[`SET_SIZE`](../../resources/LLM.txt#L7226)

### `Set.toList`

`Set.toList(set?: SET) → LIST`

Записывает элементы множества в список в порядке добавления. Выполняется для каждой подходящей цели.

- `set` — Вход.

[`SET_TO_LIST`](../../resources/LLM.txt#L7275)

### `Set.union`

`Set.union(mainSet?: SET [изменяется], otherSet?: SET)`

Добавляет в исходное множество элементы других множеств. Выполняется для каждой подходящей цели.

- `mainSet` — Читаемый и изменяемый адрес. При некоторых входах запись пропускается.

- `otherSet` — Вход.

[`SET_UNION`](../../resources/LLM.txt#L7245)

<a id="group-Sign"></a>

## Sign

### `Sign.getLine`

`Sign.getLine(location: LOCATION, number: NUMBER) → TEXT`

Читает строку таблички. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

- `location` — Вход.

- `number` — Вход. Диапазон 0…3.

[`GAME_GET_LINE_FROM_SIGN`](../../resources/LLM.txt#L5012)

### `Sign.hasText`

`Sign.hasText(location?: LOCATION, text?: TEXT, line?: NUMBER, ignoreCase?: boolean, ignoreColors?: boolean)`

Проверяет текст на табличке. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `location` — Вход.

- `text` — Вход.

- `line` — Вход.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreColors` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_GAME_SIGN_HAS_TEXT`](../../resources/LLM.txt#L8085)

### `Sign.setLine`

`Sign.setLine(location: LOCATION, text: TEXT, line?: NUMBER)`

Меняет строку таблички. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `text` — Вход.

- `line` — Вход. Диапазон 0…3. По умолчанию — 0.

[`GAME_CHANGE_SIGN`](../../resources/LLM.txt#L4940)

<a id="group-Sound"></a>

## Sound

### `Sound.play`

`Sound.play(sound: TEXT, volume?: NUMBER, pitch?: NUMBER, location?: LOCATION, category?: SoundCategory)`

Проигрывает звук для выбранных игроков. Выполняется для каждой подходящей цели.

- `sound` — Вход. Принимает идентификатор Minecraft.

- `volume` — Вход. По умолчанию — 1.

- `pitch` — Вход. Диапазон 0.5…2. По умолчанию — 1.

- `location` — Вход.

- `category` — Передайте по имени. `SoundCategory.MASTER` — По умолчанию. `SoundCategory.MUSIC` `SoundCategory.RECORDS` `SoundCategory.WEATHER` `SoundCategory.BLOCKS` `SoundCategory.HOSTILE` `SoundCategory.FRIENDLY` `SoundCategory.PLAYERS` `SoundCategory.AMBIENT` `SoundCategory.VOICE`

[`PLAYER_SOUND`](../../resources/LLM.txt#L2786)

### `Sound.stop`

`Sound.stop(sounds?: TEXT ×27)`

Останавливает указанные звуки для выбранных игроков. Выполняется для каждой подходящей цели.

- `sounds` — Вход. До 27 значений. Принимает идентификатор Minecraft.

[`PLAYER_STOP_SOUND`](../../resources/LLM.txt#L2801)

<a id="group-Spawner"></a>

## Spawner

### `Spawner.getEntityType`

`Spawner.getEntityType(location: LOCATION) → TEXT`

Читает вид сущности, заданный в рассаднике. Выполняется для каждой подходящей цели.

- `location` — Вход.

[`GAME_GET_SPAWNER_ENTITY_TYPE`](../../resources/LLM.txt#L5208)

### `Spawner.getParameter`

`Spawner.getParameter(location: LOCATION, parameter?: SpawnerParameter) → NUMBER`

Читает числовой параметр рассадника. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

- `location` — Вход.

- `parameter` — Передайте по имени. `SpawnerParameter.DELAY` — По умолчанию. `SpawnerParameter.MIN_DELAY` `SpawnerParameter.MAX_DELAY` `SpawnerParameter.COUNT` `SpawnerParameter.RANGE` `SpawnerParameter.MAX_NEARBY` `SpawnerParameter.PLAYER_RANGE`

[`GAME_GET_SPAWNER_PARAMETER`](../../resources/LLM.txt#L5183)

### `Spawner.setEntityType`

`Spawner.setEntityType(location: LOCATION, name: TEXT)`

Меняет вид сущности, создаваемой рассадником. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `name` — Вход.

[`GAME_SET_SPAWNER_ENTITY_TYPE`](../../resources/LLM.txt#L5219)

### `Spawner.setParameter`

`Spawner.setParameter(location: LOCATION, number?: NUMBER, parameter?: SpawnerParameter)`

Меняет выбранный числовой параметр рассадника. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `number` — Вход. По умолчанию — 1.

- `parameter` — Передайте по имени. `SpawnerParameter.DELAY` — По умолчанию. `SpawnerParameter.MIN_DELAY` `SpawnerParameter.MAX_DELAY` `SpawnerParameter.COUNT` `SpawnerParameter.RANGE` `SpawnerParameter.MAX_NEARBY` `SpawnerParameter.PLAYER_RANGE`

[`GAME_SET_SPAWNER_PARAMETER`](../../resources/LLM.txt#L5193)

<a id="group-Text"></a>

## Text

### `Text.changeCase`

`Text.changeCase(text: TEXT, case?: TextCase) → TEXT`

Меняет регистр букв в выбранном режиме. Выполняется для каждой подходящей цели.

- `text` — Вход.

- `case` — Передайте по имени. `TextCase.UPPER` — Верхний регистр. По умолчанию. `TextCase.LOWER` — Нижний регистр. `TextCase.SWAP` — Обмен регистра.

[`VARIABLE_SET_TEXT_CASE`](../../resources/LLM.txt#L5975)

### `Text.charAt`

`Text.charAt(text: TEXT, index?: NUMBER) → TEXT`

Читает символ на указанной позиции. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `text` — Вход.

- `index` — Вход. По умолчанию — 0.

[`VARIABLE_GET_SYMBOL_BY_INDEX`](../../resources/LLM.txt#L5896)

### `Text.charCode`

`Text.charCode(text: TEXT) → NUMBER`

Читает числовой код символа. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `text` — Вход.

[`VARIABLE_GET_NUMBER_OF_CHAR`](../../resources/LLM.txt#L6007)

### `Text.contains`

`Text.contains(text?: TEXT, texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)`

Проверяет наличие подстроки. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `text` — Вход.

- `texts` — Вход. До 27 значений.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreColors` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_VARIABLE_TEXT_CONTAINS`](../../resources/LLM.txt#L7375)

### `Text.endsWith`

`Text.endsWith(text?: TEXT, texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)`

Проверяет, заканчивается ли текст одним из указанных суффиксов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `text` — Вход.

- `texts` — Вход. До 27 значений.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreColors` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_VARIABLE_TEXT_ENDS_WITH`](../../resources/LLM.txt#L7442)

### `Text.equals`

`Text.equals(text?: TEXT, texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)`

Сравнивает текст с указанными вариантами. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `text` — Вход.

- `texts` — Вход. До 27 значений.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreColors` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_VARIABLE_TEXT_EQUALS`](../../resources/LLM.txt#L7361)

### `Text.fromCharCode`

`Text.fromCharCode(number?: NUMBER) → TEXT`

Создаёт символ по его числовому коду. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `number` — Вход. По умолчанию — 0.

[`VARIABLE_GET_CHAR_OF_NUMBER`](../../resources/LLM.txt#L5997)

### `Text.hexFromHsb`

`Text.hexFromHsb(hue?: NUMBER, sat?: NUMBER, bright?: NUMBER) → TEXT`

Строит HEX-цвет из значений HSB. Выполняется для каждой подходящей цели.

- `hue` — Вход. Единицы — градусы. По умолчанию — 1.

- `sat` — Вход. Диапазон 0…100. По умолчанию — 1.

- `bright` — Вход. Диапазон 0…100. По умолчанию — 1.

[`VARIABLE_CREATE_HEX_FROM_HSB`](../../resources/LLM.txt#L6029)

### `Text.hexFromHsl`

`Text.hexFromHsl(hue?: NUMBER, sat?: NUMBER, light?: NUMBER) → TEXT`

Строит HEX-цвет из значений HSL. Выполняется для каждой подходящей цели.

- `hue` — Вход. Единицы — градусы. По умолчанию — 1.

- `sat` — Вход. Диапазон 0…100. По умолчанию — 1.

- `light` — Вход. Диапазон 0…100. По умолчанию — 1.

[`VARIABLE_CREATE_HEX_FROM_HSL`](../../resources/LLM.txt#L6039)

### `Text.hexFromRgb`

`Text.hexFromRgb(red?: NUMBER, green?: NUMBER, blue?: NUMBER) → TEXT`

Строит HEX-цвет из значений RGB. Выполняется для каждой подходящей цели.

- `red` — Вход. Диапазон 0…255. По умолчанию — 1.

- `green` — Вход. Диапазон 0…255. По умолчанию — 1.

- `blue` — Вход. Диапазон 0…255. По умолчанию — 1.

[`VARIABLE_CREATE_HEX_FROM_RGB`](../../resources/LLM.txt#L6017)

### `Text.indexOf`

`Text.indexOf(text: TEXT, search: TEXT, from?: NUMBER, last?: boolean) → NUMBER`

Ищет позицию подстроки. Позиции считаются с 0. Выполняется для каждой подходящей цели.

- `text` — Вход.

- `search` — Вход.

- `from` — Вход. По умолчанию — 0.

- `last` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`VARIABLE_GET_INDEX_OF_SUBTEXT`](../../resources/LLM.txt#L5907)

### `Text.join`

`Text.join(texts?: TEXT ×27, separator?: Separator) → TEXT`

Соединяет значения в текст с выбранным разделителем. Результат обрезается до 1024 символов. Выполняется для каждой подходящей цели.

- `texts` — Вход. До 27 значений.

- `separator` — Передайте по имени. `Separator.NONE` — Без разделителя. По умолчанию. `Separator.SPACE` — Пробел. `Separator.NEW_LINE` — Перевод строки.

[`VARIABLE_COMBINE_TEXTS`](../../resources/LLM.txt#L5821)

### `Text.length`

`Text.length(text: TEXT) → NUMBER`

Читает длину текста. Выполняется для каждой подходящей цели.

- `text` — Вход.

[`VARIABLE_GET_TEXT_LENGTH`](../../resources/LLM.txt#L5886)

### `Text.matchesRegex`

`Text.matchesRegex(regex?: TEXT, texts?: TEXT ×27, ignoreCase?: boolean, match?: Match, ignoreColors?: boolean)`

Сравнивает весь текст с регулярным выражением Java. Для поиска внутри строки можно обрамить образец `.*`. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `regex` — Вход.

- `texts` — Вход. До 27 значений.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `match` — Передайте по имени. `Match.ANY` — По умолчанию. `Match.ALL`

- `ignoreColors` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_VARIABLE_TEXT_EQUALS_REGEX`](../../resources/LLM.txt#L7456)

### `Text.parseNumber`

`Text.parseNumber(text: TEXT) → NUMBER`

Читает число из всей строки, например `-3.5`. Пробелы, знак `+` и научная запись не принимаются. При ошибке прежний выход сохраняется. Выполняется для каждой подходящей цели.

- `text` — Вход.

[`VARIABLE_PARSE_NUMBER`](../../resources/LLM.txt#L5834)

### `Text.regexGroup`

`Text.regexGroup(text: TEXT, regex: TEXT, group?: NUMBER) → TEXT`

Читает группу совпадения регулярного выражения. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `text` — Вход.

- `regex` — Вход.

- `group` — Вход. По умолчанию — 0.

[`VARIABLE_GET_GROUP_OF_REGEX`](../../resources/LLM.txt#L5961)

### `Text.repeat`

`Text.repeat(text: TEXT, count?: NUMBER) → TEXT`

Повторяет текст заданное число раз. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `text` — Вход.

- `count` — Вход.

[`VARIABLE_REPEAT_TEXT`](../../resources/LLM.txt#L5846)

### `Text.replace`

`Text.replace(text: TEXT, search?: TEXT, replacement?: TEXT, ignoreCase?: boolean, ignoreColors?: boolean) → TEXT`

Заменяет совпавший текст буквальным образцом. Выполняется для каждой подходящей цели.

- `text` — Вход.

- `search` — Вход.

- `replacement` — Вход.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreColors` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`VARIABLE_REPLACE_TEXT`](../../resources/LLM.txt#L5923)

### `Text.replaceRegex`

`Text.replaceRegex(text: TEXT, regex: TEXT, replace: TEXT, firstOnly?: boolean, ignoreCase?: boolean, multiline?: boolean, literal?: boolean, unixLines?: boolean, comments?: boolean, dotAll?: boolean, canonicalEquivalence?: boolean) → TEXT`

Заменяет совпадения по регулярному выражению. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `text` — Вход.

- `regex` — Вход.

- `replace` — Вход.

- `firstOnly` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `multiline` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `literal` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `unixLines` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `comments` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `dotAll` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `canonicalEquivalence` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`VARIABLE_REPLACE_TEXT_BY_REGEX`](../../resources/LLM.txt#L5939)

### `Text.slice`

`Text.slice(text: TEXT, start?: NUMBER, end?: NUMBER, mode?: TextRange) → TEXT`

Вырезает часть текста по начальной и конечной позициям. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `text` — Вход.

- `start` — Вход. По умолчанию — 0.

- `end` — Вход. По умолчанию — 1.

- `mode` — Передайте по имени. `TextRange.REMOVE` — По умолчанию. `TextRange.KEEP`

[`VARIABLE_CUT_TEXT`](../../resources/LLM.txt#L5857)

### `Text.split`

`Text.split(text: TEXT, separator?: TEXT) → list<text>`

Разбивает текст буквальным разделителем. По умолчанию используется пробел. Пустые части в конце отбрасываются. Выполняется для каждой подходящей цели.

- `text` — Вход.

- `separator` — Вход. По умолчанию — пробел.

[`VARIABLE_SPLIT_TEXT`](../../resources/LLM.txt#L5874)

### `Text.startsWith`

`Text.startsWith(text?: TEXT, texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)`

Проверяет, начинается ли текст с одного из указанных префиксов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `text` — Вход.

- `texts` — Вход. До 27 значений.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreColors` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_VARIABLE_TEXT_STARTS_WITH`](../../resources/LLM.txt#L7428)

### `Text.stripColors`

`Text.stripColors(text: TEXT) → TEXT`

Удаляет из текста коды цвета и оформления. Выполняется для каждой подходящей цели.

- `text` — Вход.

[`VARIABLE_CLEAR_COLORS_FROM_TEXT`](../../resources/LLM.txt#L5987)

<a id="group-Time"></a>

## Time

### `Time.formatTimestamp`

`Time.formatTimestamp(milliseconds?: NUMBER, pattern?: TEXT, language?: TEXT, format?: TimestampFormat) → TEXT`

Форматирует время из миллисекунд Unix в текст. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `milliseconds` — Вход. Единицы — миллисекунды. По умолчанию — 0.

- `pattern` — Вход. Передайте по имени.

- `language` — Вход. Передайте по имени.

- `format` — Передайте по имени. `TimestampFormat.DATE_TIME` — По умолчанию. `TimestampFormat.DATE` `TimestampFormat.TIME` `TimestampFormat.DAY_TIME` `TimestampFormat.CUSTOM`

[`VARIABLE_SET_TIMESTAMP_FROM_UNIX_TIME`](../../resources/LLM.txt#L6416)

### `Time.getTimestamp`

`Time.getTimestamp() → TEXT`

Записывает текущие дату и время в часовом поясе сервера. Выполняется для каждой подходящей цели.

[`VARIABLE_SET_TIMESTAMP`](../../resources/LLM.txt#L6397)

### `Time.getUnixTime`

`Time.getUnixTime() → NUMBER`

Записывает текущее время в миллисекундах с начала эпохи Unix. Выполняется для каждой подходящей цели.

[`VARIABLE_SET_UNIX_TIME`](../../resources/LLM.txt#L6406)

### `Time.timestamp`

`Time.timestamp → TEXT`

Дата и время сервера в виде текста с долями секунды.

Точная форма — `Value.CURRENT_TIMESTAMP`.

[`CURRENT_TIMESTAMP`](../../resources/LLM.txt#L2722)

### `Time.unixTime`

`Time.unixTime → NUMBER`

Текущее время в миллисекундах с начала эпохи Unix.

Точная форма — `Value.CURRENT_UNIX_TIME`.

[`CURRENT_UNIX_TIME`](../../resources/LLM.txt#L2717)

<a id="group-Transfer"></a>

## Transfer

### `Transfer.read`

`Transfer.read(channelName?: TEXT) → ANY`

Читает последнее полученное значение по каналу. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

- `channelName` — Вход. Текст читается буквально.

[`PLOT_DATA_TRANSFER_READ`](../../resources/LLM.txt#L4440)

### `Transfer.send`

`Transfer.send(to?: NUMBER, channel?: TEXT, values?: ANY ×27)`

Отправляет значение по каналу на плот того же владельца. Выполняется для каждой подходящей цели.

- `to` — Вход.

- `channel` — Вход. Текст читается буквально.

- `values` — Вход. До 27 значений.

[`PLOT_DATA_TRANSFER_WRITE`](../../resources/LLM.txt#L4452)

### `Transfer.sendList`

`Transfer.sendList(to?: NUMBER, channel?: TEXT, list?: LIST)`

Отправляет список по каналу на плот того же владельца. Выполняется для каждой подходящей цели.

- `to` — Вход.

- `channel` — Вход. Текст читается буквально.

- `list` — Вход.

[`PLOT_DATA_TRANSFER_WRITE_LIST`](../../resources/LLM.txt#L4466)

<a id="group-Var"></a>

## Var

### `Var.between`

`Var.between(number?: NUMBER, num1?: NUMBER, num2?: NUMBER, includeLower?: boolean, includeUpper?: boolean)`

Проверяет, попадает ли число между границами. Границы могут быть открытыми или закрытыми. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `number` — Вход.

- `num1` — Вход.

- `num2` — Вход.

- `includeLower` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `includeUpper` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_VARIABLE_COMPARE_NUMBER`](../../resources/LLM.txt#L7345)

### `Var.compareNumber`

`Var.compareNumber(num1?: NUMBER, num2?: NUMBER, operator?: Comparison)`

Сравнивает два числа в заданном режиме. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `num1` — Вход.

- `num2` — Вход.

- `operator` — Передайте по имени. `Comparison.GT` — Больше. По умолчанию. `Comparison.GTE` — Больше или равно. `Comparison.LT` — Меньше. `Comparison.LTE` — Меньше или равно.

[`IF_VARIABLE_EASY_COMPARE_NUMBER`](../../resources/LLM.txt#L7332)

### `Var.equals`

`Var.equals(obj?: ANY, objects?: ANY ×27)`

Проверяет совпадение значения с одним из вариантов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `obj` — Вход.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_EQUALS`](../../resources/LLM.txt#L7308)

### `Var.exist`

`Var.exist(variable?: VARIABLE)`

Проверяет существование переменной по адресу. Проверяется первая цель. При пустой выборке условие даёт `true`.

- `variable` — Проверяемый адрес.

[`IF_VARIABLE_EXIST`](../../resources/LLM.txt#L7389)

### `Var.getVariableNames`

`Var.getVariableNames() → list<text>`

Собирает имена переменных плота в список. При нехватке бюджета элементов запись пропускается. Выполняется для каждой подходящей цели.

[`VARIABLE_GET_VARIABLE_NAMES`](../../resources/LLM.txt#L5513)

### `Var.notEquals`

`Var.notEquals(obj?: ANY, objects?: ANY ×27)`

Проверяет отсутствие совпадений. У целых игровых значений сравнение отличается от оператора `!=`. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `obj` — Вход.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_NOT_EQUALS`](../../resources/LLM.txt#L7320)

### `Var.randomValue`

`Var.randomValue(values?: ANY ×27) → ANY`

Записывает один случайный вариант из группы значений. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `values` — Вход. До 27 значений.

[`VARIABLE_SET_RAND_VALUE`](../../resources/LLM.txt#L5502)

### `Var.typeEquals`

`Var.typeEquals(value?: ANY, state?: MARKER)`

Проверяет тип текущего значения. Коллекции и вид сущности этим условием не проверяются. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `value` — Вход.

- `state` — Передайте по имени. `TEXT` — По умолчанию. `NUMBER` `LOCATION` `VECTOR` `POTION` `PARTICLE` `ITEM` `TEXT_COMPONENT`

[`IF_VARIABLE_TYPE_EQUALS`](../../resources/LLM.txt#L7544)

### `Var.valueOf`

`Var.valueOf(values?: ANY ×27, separator?: Separator) → ANY`

Записывает значение или объединяет переданные входы в текст. Выполняется для каждой подходящей цели.

- `values` — Вход. До 27 значений.

- `separator` — Передайте по имени. `Separator.NONE` — Без разделителя. По умолчанию. `Separator.SPACE` — Пробел. `Separator.NEW_LINE` — Перевод строки.

[`VARIABLE_SET`](../../resources/LLM.txt#L5486)

<a id="group-Vector"></a>

## Vector

### `Vector.add`

`Vector.add(vector: VECTOR, vectors: VECTOR ×27) → VECTOR`

Складывает векторы. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `vector` — Вход.

- `vectors` — Вход. До 27 значений.

[`VARIABLE_SUM_OF_VECTORS`](../../resources/LLM.txt#L6655)

### `Vector.align`

`Vector.align(vector: VECTOR, unitLength?: boolean) → VECTOR`

Направляет вектор вдоль одной координатной оси. Выполняется для каждой подходящей цели.

- `vector` — Вход.

- `unitLength` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`VARIABLE_ALIGN_VECTOR`](../../resources/LLM.txt#L6728)

### `Vector.angle`

`Vector.angle(vector: VECTOR, vector2: VECTOR, unit?: AngleUnit) → NUMBER`

Измеряет угол между векторами в градусах, от 0 до 180. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `vector` — Вход.

- `vector2` — Вход.

- `unit` — Передайте по имени. `AngleUnit.DEGREES` — Градусы. По умолчанию. `AngleUnit.RADIANS` — Радианы.

[`VARIABLE_GET_ANGLE_BETWEEN_VECTORS`](../../resources/LLM.txt#L6751)

### `Vector.betweenLocations`

`Vector.betweenLocations(from: LOCATION, to: LOCATION) → VECTOR`

Вычисляет вектор от первой локации ко второй. Выполняется для каждой подходящей цели.

- `from` — Вход.

- `to` — Вход.

[`VARIABLE_CREATE_VECTOR_BETWEEN_LOCATIONS`](../../resources/LLM.txt#L6582)

### `Vector.blockFace`

`Vector.blockFace(vector: VECTOR) → TEXT`

Определяет сторону блока по направлению вектора. Выполняется для каждой подходящей цели.

- `vector` — Вход.

[`VARIABLE_GET_BLOCK_FACE_OF_VECTOR`](../../resources/LLM.txt#L6806)

### `Vector.coordinate`

`Vector.coordinate(vector: VECTOR, axis?: Axis) → NUMBER`

Читает компонент вектора по оси. Выполняется для каждой подходящей цели.

- `vector` — Вход.

- `axis` — Передайте по имени. `Axis.X` — По умолчанию. `Axis.Y` `Axis.Z`

[`VARIABLE_GET_COORDINATE_OF_VECTOR`](../../resources/LLM.txt#L6603)

### `Vector.cross`

`Vector.cross(vector: VECTOR, vector2: VECTOR) → VECTOR`

Вычисляет векторное произведение. Выполняется для каждой подходящей цели.

- `vector` — Вход.

- `vector2` — Вход.

[`VARIABLE_CROSS_PRODUCT_OF_VECTORS`](../../resources/LLM.txt#L6706)

### `Vector.divide`

`Vector.divide(vector: VECTOR, vector2: VECTOR) → VECTOR`

Делит один вектор на другой по компонентам. Выполняется для каждой подходящей цели.

- `vector` — Вход.

- `vector2` — Вход.

[`VARIABLE_DIVIDE_VECTORS`](../../resources/LLM.txt#L6684)

### `Vector.dot`

`Vector.dot(vector: VECTOR, vector2: VECTOR) → NUMBER`

Вычисляет скалярное произведение векторов. Выполняется для каждой подходящей цели.

- `vector` — Вход.

- `vector2` — Вход.

[`VARIABLE_SCALAR_PRODUCT_OF_VECTORS`](../../resources/LLM.txt#L6695)

### `Vector.fromBlockFace`

`Vector.fromBlockFace(face: TEXT) → VECTOR`

Создаёт вектор по направлению стороны блока. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `face` — Вход.

[`VARIABLE_CREATE_VECTOR_WITH_BLOCK_FACE`](../../resources/LLM.txt#L6593)

### `Vector.fromCoordinates`

`Vector.fromCoordinates(x?: NUMBER, y?: NUMBER, z?: NUMBER) → VECTOR`

Создаёт вектор из трёх компонентов. Выполняется для каждой подходящей цели.

- `x` — Вход. По умолчанию — 1.

- `y` — Вход. По умолчанию — 1.

- `z` — Вход. По умолчанию — 1.

[`VARIABLE_CREATE_VECTOR`](../../resources/LLM.txt#L6570)

### `Vector.length`

`Vector.length(vector: VECTOR) → NUMBER`

Вычисляет длину вектора. Выполняется для каждой подходящей цели.

- `vector` — Вход.

[`VARIABLE_GET_LENGTH_OF_VECTOR`](../../resources/LLM.txt#L6636)

### `Vector.midpoint`

`Vector.midpoint(vector: VECTOR, vector2: VECTOR) → VECTOR`

Вычисляет средний вектор между двумя векторами. Выполняется для каждой подходящей цели.

- `vector` — Вход.

- `vector2` — Вход.

[`VARIABLE_GET_MID_POINT_BETWEEN_VECTORS`](../../resources/LLM.txt#L6742)

### `Vector.multiply`

`Vector.multiply(vector: VECTOR, vector2: VECTOR) → VECTOR`

Перемножает соответствующие компоненты векторов. Выполняется для каждой подходящей цели.

- `vector` — Вход.

- `vector2` — Вход.

[`VARIABLE_HADAMARD_PRODUCT_OF_VECTORS`](../../resources/LLM.txt#L6717)

### `Vector.reflect`

`Vector.reflect(vector: VECTOR, vector2: VECTOR, scale?: NUMBER) → VECTOR`

Отражает вектор относительно нормали. Выполняется для каждой подходящей цели.

- `vector` — Вход.

- `vector2` — Вход.

- `scale` — Вход. По умолчанию — 1.

[`VARIABLE_REFLECT_VECTOR`](../../resources/LLM.txt#L6764)

### `Vector.rotateAround`

`Vector.rotateAround(vector: VECTOR, vector2: VECTOR, angle?: NUMBER, unit?: AngleUnit) → VECTOR`

Поворачивает вектор вокруг другого вектора. Выполняется для каждой подходящей цели.

- `vector` — Вход.

- `vector2` — Вход.

- `angle` — Вход. По умолчанию — 1.

- `unit` — Передайте по имени. `AngleUnit.DEGREES` — Градусы. По умолчанию. `AngleUnit.RADIANS` — Радианы.

[`VARIABLE_ROTATE_VECTOR_AROUND_ANOTHER_VECTOR`](../../resources/LLM.txt#L6776)

### `Vector.rotateOnAxis`

`Vector.rotateOnAxis(vector: VECTOR, angle?: NUMBER, axis?: Axis, unit?: AngleUnit) → VECTOR`

Поворачивает вектор вокруг координатной оси. Выполняется для каждой подходящей цели.

- `vector` — Вход.

- `angle` — Вход. По умолчанию — 1.

- `axis` — Передайте по имени. `Axis.X` — По умолчанию. `Axis.Y` `Axis.Z`

- `unit` — Передайте по имени. `AngleUnit.DEGREES` — Градусы. По умолчанию. `AngleUnit.RADIANS` — Радианы.

[`VARIABLE_ROTATE_VECTOR_AROUND_AXIS`](../../resources/LLM.txt#L6791)

### `Vector.scale`

`Vector.scale(vector: VECTOR, number?: NUMBER) → VECTOR`

Умножает компоненты вектора на число. Выполняется для каждой подходящей цели.

- `vector` — Вход.

- `number` — Вход. По умолчанию — 1.

[`VARIABLE_MULTIPLY_VECTOR_BY_NUMBER`](../../resources/LLM.txt#L6673)

### `Vector.subtract`

`Vector.subtract(vector: VECTOR, vectors: VECTOR ×27) → VECTOR`

Вычитает один вектор из другого. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `vector` — Вход.

- `vectors` — Вход. До 27 значений.

[`VARIABLE_DIFFERENCE_OF_VECTORS`](../../resources/LLM.txt#L6664)

### `Vector.unpack`

`Vector.unpack(vector: VECTOR) → { x?: NUMBER, y?: NUMBER, z?: NUMBER }`

Раскладывает вектор по указанным переменным X, Y и Z. Выполняется для каждой подходящей цели. Выберите результаты слева от `=` по имени через `{…}` или по позиции через `[…]`.

- `vector` — Вход.

[`VARIABLE_GET_COORDINATES_OF_VECTOR`](../../resources/LLM.txt#L6613)

### `Vector.withCoordinate`

`Vector.withCoordinate(vector: VECTOR, value?: NUMBER, axis?: Axis) → VECTOR`

Меняет один компонент вектора. Выполняется для каждой подходящей цели.

- `vector` — Вход.

- `value` — Вход. По умолчанию — 1.

- `axis` — Передайте по имени. `Axis.X` — По умолчанию. `Axis.Y` `Axis.Z`

[`VARIABLE_SET_COORDINATE_OF_VECTOR`](../../resources/LLM.txt#L6625)

### `Vector.withLength`

`Vector.withLength(vector: VECTOR, length?: NUMBER) → VECTOR`

Задаёт длину вектора, сохраняя направление. Выполняется для каждой подходящей цели.

- `vector` — Вход.

- `length` — Вход. По умолчанию — 1.

[`VARIABLE_SET_LENGTH_OF_VECTOR`](../../resources/LLM.txt#L6644)

<a id="group-World"></a>

## World

### `World.actionCounter`

`World.actionCounter → NUMBER`

Число действий, уже выполненных в текущем окне лимита.

Точная форма — `Value.PLOT_ACTION_COUNTER`.

[`PLOT_ACTION_COUNTER`](../../resources/LLM.txt#L2732)

### `World.blocksLimitRemain`

`World.blocksLimitRemain → NUMBER`

Сколько блоков ещё можно изменить в текущей секунде.

Точная форма — `Value.PLOT_BLOCKS_LIMIT_REMAIN`.

[`PLOT_BLOCKS_LIMIT_REMAIN`](../../resources/LLM.txt#L2727)

### `World.explode`

`World.explode(at: LOCATION ×9, power?: NUMBER, startFire?: boolean, breakBlocks?: boolean)`

Создаёт взрыв с указанными параметрами. Выполняется для каждой подходящей цели.

- `at` — Вход. До 9 значений.

- `power` — Вход. Передайте по имени. Диапазон 0…5. По умолчанию — 1.

- `startFire` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `breakBlocks` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

[`GAME_CREATE_EXPLOSION`](../../resources/LLM.txt#L5229)

### `World.id`

`World.id → NUMBER`

Числовой ID плота для передачи данных между мирами.

Точная форма — `Value.PLOT_ID`.

[`PLOT_ID`](../../resources/LLM.txt#L2737)

### `World.launchFirework`

`World.launchFirework(item?: ITEM, at: LOCATION ×12, name?: TEXT, power?: NUMBER, glowing?: boolean)`

Запускает фейерверк с указанными параметрами. Выполняется для каждой подходящей цели.

- `item` — Вход.

- `at` — Вход. До 12 значений.

- `name` — Вход. Передайте по имени.

- `power` — Вход. Передайте по имени. Диапазон 0…3.

- `glowing` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`GAME_LAUNCH_FIREWORK`](../../resources/LLM.txt#L4693)

### `World.likes`

`World.likes → NUMBER`

Число отметок «Нравится» у плота.

Точная форма — `Value.PLOT_LIKES`.

[`PLOT_LIKES`](../../resources/LLM.txt#L2687)

### `World.online`

`World.online → NUMBER`

Число игроков в мире, включая игроков в режимах кода и строительства.

Точная форма — `Value.PLOT_ONLINE`.

[`PLOT_ONLINE`](../../resources/LLM.txt#L2682)

### `World.playFireworkExplosion`

`World.playFireworkExplosion(item?: ITEM, at?: LOCATION ×9)`

Проигрывает эффект взрыва фейерверка. Выполняется для каждой подходящей цели.

- `item` — Вход.

- `at` — Вход. До 9 значений.

[`GAME_PLAY_FIREWORK_EXPLOSION`](../../resources/LLM.txt#L5243)

### `World.points`

`World.points → NUMBER`

Очки рейтинга плота.

Точная форма — `Value.PLOT_POINTS`.

[`PLOT_POINTS`](../../resources/LLM.txt#L2702)

### `World.setDifficulty`

`World.setDifficulty(difficulty?: Difficulty)`

Меняет сложность плота. Выполняется один раз, в том числе при пустой выборке.

- `difficulty` — `Difficulty.PEACEFUL` — Мирная. По умолчанию. `Difficulty.EASY` — Лёгкая. `Difficulty.NORMAL` — Нормальная. `Difficulty.HARD` — Сложная.

[`GAME_SET_WORLD_DIFFICULTY`](../../resources/LLM.txt#L5387)

### `World.setGameRule`

`World.setGameRule(rule?: GameRule, value?: TEXT)`

Меняет выбранное игровое правило. Выполняется один раз, входы читаются по первой цели.

- `rule` — `GameRule.FIRE_SPREAD` — По умолчанию. `GameRule.MOB_GRIEFING` `GameRule.MOB_DROPS` `GameRule.BLOCK_DROPS` `GameRule.ENTITY_DROPS` `GameRule.NATURAL_REGENERATION` `GameRule.DAYLIGHT_CYCLE` `GameRule.RANDOM_TICK_SPEED` `GameRule.WEATHER_CYCLE`

- `value` — Вход.

[`GAME_SET_GAME_RULE_VALUE`](../../resources/LLM.txt#L5376)

### `World.setPvpParams`

`World.setPvpParams(horizontal?: NUMBER, vertical?: NUMBER, verticalLimit?: NUMBER, extraHorizontal?: NUMBER, extraVertical?: NUMBER, playerHitDelay?: NUMBER, mobHitDelay?: NUMBER, critMultiplier?: NUMBER)`

Настраивает сражения между игроками. Выполняется один раз, входы читаются по первой цели.

- `horizontal` — Вход. Передайте по имени. Диапазон 0…2.

- `vertical` — Вход. Передайте по имени. Диапазон 0…2.

- `verticalLimit` — Вход. Передайте по имени. Диапазон 0…2.

- `extraHorizontal` — Вход. Передайте по имени. Диапазон 0…2.

- `extraVertical` — Вход. Передайте по имени. Диапазон 0…2.

- `playerHitDelay` — Вход. Передайте по имени. Единицы — тики. Диапазон 1…100.

- `mobHitDelay` — Вход. Передайте по имени. Диапазон 1…100.

- `critMultiplier` — Вход. Передайте по имени. Диапазон 0…10.

[`GAME_SET_PVP_PARAMS`](../../resources/LLM.txt#L5394)

### `World.setTime`

`World.setTime(time?: NUMBER, unit?: WorldTimeUnit)`

Меняет игровое время плота. Выполняется один раз, входы читаются по первой цели.

- `time` — Вход. По умолчанию — 1200.

- `unit` — Передайте по имени. `WorldTimeUnit.HOURS` — По умолчанию. `WorldTimeUnit.TICKS`

[`GAME_TIME`](../../resources/LLM.txt#L5364)

### `World.spawnItem`

`World.spawnItem(item: ITEM, at: LOCATION ×18, name?: TEXT, delay?: NUMBER, glowing?: boolean, gravity?: boolean)`

Выбрасывает предмет на заданных локациях. Выполняется для каждой подходящей цели.

- `item` — Вход.

- `at` — Вход. До 18 значений.

- `name` — Вход. Передайте по имени.

- `delay` — Вход. Передайте по имени. Единицы — тики.

- `glowing` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `gravity` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

[`GAME_SPAWN_ITEM`](../../resources/LLM.txt#L4677)

### `World.spawnLightning`

`World.spawnLightning(location: LOCATION, visualOnly?: boolean)`

Вызывает молнию в указанной точке. Выполняется для каждой подходящей цели.

- `location` — Вход.

- `visualOnly` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`GAME_SPAWN_LIGHTNING`](../../resources/LLM.txt#L4756)

### `World.spawnMob`

`World.spawnMob(mob?: ITEM, at: LOCATION ×18, name?: TEXT, maxHp?: NUMBER, currentHp?: NUMBER, speed?: NUMBER, damage?: NUMBER, followRange?: NUMBER, age?: NUMBER, potions?: POTION ×9, duration?: NUMBER, amplifier?: NUMBER, helmet?: ITEM, chestplate?: ITEM, leggings?: ITEM, boots?: ITEM, helmetDrop?: NUMBER, chestplateDrop?: NUMBER, leggingsDrop?: NUMBER, bootsDrop?: NUMBER, mainHand?: ITEM, offHand?: ITEM, mainHandDrop?: NUMBER, offHandDrop?: NUMBER, silent?: boolean, glowing?: boolean, persistent?: boolean, gravity?: boolean, invulnerable?: boolean, alwaysShowName?: boolean, lockAge?: boolean, tamed?: boolean, ai?: boolean, ambientParticles?: boolean, canPickUpItems?: boolean)`

Создаёт сущность на каждой локации. Вид задаётся предметом, например яйцом призыва. Выполняется для каждой подходящей цели.

- `mob` — Вход.

- `at` — Вход. До 18 значений.

- `name` — Вход. Передайте по имени.

- `maxHp` — Вход. Передайте по имени. Диапазон 0.1…1000000.

- `currentHp` — Вход. Передайте по имени.

- `speed` — Вход. Передайте по имени. Диапазон 0…1000.

- `damage` — Вход. Передайте по имени. Диапазон 0…2048.

- `followRange` — Вход. Передайте по имени. Диапазон 0…2048.

- `age` — Вход. Передайте по имени. Единицы — тики.

- `potions` — Вход. Передайте по имени. До 9 значений.

- `duration` — Вход. Передайте по имени. Единицы — тики.

- `amplifier` — Вход. Передайте по имени.

- `helmet` — Вход. Передайте по имени.

- `chestplate` — Вход. Передайте по имени.

- `leggings` — Вход. Передайте по имени.

- `boots` — Вход. Передайте по имени.

- `helmetDrop` — Вход. Передайте по имени. Диапазон 0…100. По умолчанию — 0.

- `chestplateDrop` — Вход. Передайте по имени. Диапазон 0…100. По умолчанию — 0.

- `leggingsDrop` — Вход. Передайте по имени. Диапазон 0…100. По умолчанию — 0.

- `bootsDrop` — Вход. Передайте по имени. Диапазон 0…100. По умолчанию — 0.

- `mainHand` — Вход. Передайте по имени.

- `offHand` — Вход. Передайте по имени.

- `mainHandDrop` — Вход. Передайте по имени. Диапазон 0…100. По умолчанию — 0.

- `offHandDrop` — Вход. Передайте по имени. Диапазон 0…100. По умолчанию — 0.

- `silent` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `glowing` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `persistent` — Передайте по имени. `false` — Выключить. `true` — Включить.

- `gravity` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

- `invulnerable` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `alwaysShowName` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `lockAge` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `tamed` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ai` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

- `ambientParticles` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `canPickUpItems` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`GAME_SPAWN_MOB`](../../resources/LLM.txt#L4580)

### `World.spawnNpc`

`World.spawnNpc(mob?: ITEM, at: LOCATION ×18, name?: TEXT, maxHp?: NUMBER, currentHp?: NUMBER, speed?: NUMBER, damage?: NUMBER, followRange?: NUMBER, skin?: TEXT, age?: NUMBER, potions?: POTION ×9, duration?: NUMBER, amplifier?: NUMBER, helmet?: ITEM, chestplate?: ITEM, leggings?: ITEM, boots?: ITEM, helmetDrop?: NUMBER, chestplateDrop?: NUMBER, leggingsDrop?: NUMBER, bootsDrop?: NUMBER, mainHand?: ITEM, offHand?: ITEM, mainHandDrop?: NUMBER, offHandDrop?: NUMBER, silent?: boolean, glowing?: boolean, persistent?: boolean, gravity?: boolean, invulnerable?: boolean, lockAge?: boolean, tamed?: boolean, ai?: boolean, ambientParticles?: boolean, canPickUpItems?: boolean)`

Создаёт NPC на заданных локациях. Выполняется для каждой подходящей цели.

- `mob` — Вход.

- `at` — Вход. До 18 значений.

- `name` — Вход. Передайте по имени.

- `maxHp` — Вход. Передайте по имени. Диапазон 0.1…1000000.

- `currentHp` — Вход. Передайте по имени.

- `speed` — Вход. Передайте по имени. Диапазон 0…1000.

- `damage` — Вход. Передайте по имени. Диапазон 0…2048.

- `followRange` — Вход. Передайте по имени. Диапазон 0…2048.

- `skin` — Вход. Передайте по имени.

- `age` — Вход. Передайте по имени. Единицы — тики.

- `potions` — Вход. Передайте по имени. До 9 значений.

- `duration` — Вход. Передайте по имени. Единицы — тики.

- `amplifier` — Вход. Передайте по имени.

- `helmet` — Вход. Передайте по имени.

- `chestplate` — Вход. Передайте по имени.

- `leggings` — Вход. Передайте по имени.

- `boots` — Вход. Передайте по имени.

- `helmetDrop` — Вход. Передайте по имени. Диапазон 0…100. По умолчанию — 0.

- `chestplateDrop` — Вход. Передайте по имени. Диапазон 0…100. По умолчанию — 0.

- `leggingsDrop` — Вход. Передайте по имени. Диапазон 0…100. По умолчанию — 0.

- `bootsDrop` — Вход. Передайте по имени. Диапазон 0…100. По умолчанию — 0.

- `mainHand` — Вход. Передайте по имени.

- `offHand` — Вход. Передайте по имени.

- `mainHandDrop` — Вход. Передайте по имени. Диапазон 0…100. По умолчанию — 0.

- `offHandDrop` — Вход. Передайте по имени. Диапазон 0…100. По умолчанию — 0.

- `silent` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

- `glowing` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `persistent` — Передайте по имени. `false` — Выключить. `true` — Включить.

- `gravity` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

- `invulnerable` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

- `lockAge` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `tamed` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ai` — Передайте по имени. `false` — Выключить. `true` — Включить.

- `ambientParticles` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

- `canPickUpItems` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`GAME_SPAWN_NPC`](../../resources/LLM.txt#L4629)

### `World.spawnTnt`

`World.spawnTnt(at: LOCATION ×9, name?: TEXT, power?: NUMBER, fuse?: NUMBER, glowing?: boolean, gravity?: boolean)`

Создаёт подожжённый TNT на заданных локациях. Выполняется для каждой подходящей цели.

- `at` — Вход. До 9 значений.

- `name` — Вход. Передайте по имени.

- `power` — Вход. Передайте по имени. Диапазон -5…5.

- `fuse` — Вход. Передайте по имени. Единицы — тики.

- `glowing` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `gravity` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

[`GAME_SPAWN_TNT`](../../resources/LLM.txt#L4708)

### `World.spawnVehicle`

`World.spawnVehicle(item?: ITEM, at: LOCATION ×9, name?: TEXT, speed?: NUMBER, block?: ITEM, glowing?: boolean, gravity?: boolean, invulnerable?: boolean, slowWhenEmpty?: boolean, silent?: boolean)`

Создаёт транспорт на заданных локациях. Выполняется для каждой подходящей цели.

- `item` — Вход.

- `at` — Вход. До 9 значений.

- `name` — Вход. Передайте по имени.

- `speed` — Вход. Передайте по имени. Диапазон 0…1.9.

- `block` — Вход. Передайте по имени.

- `glowing` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `gravity` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

- `invulnerable` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `slowWhenEmpty` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `silent` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`GAME_SPAWN_VEHICLE`](../../resources/LLM.txt#L4724)

### `World.spawnXpOrb`

`World.spawnXpOrb(xp?: NUMBER, at: LOCATION ×18, name?: TEXT, gravity?: boolean)`

Создаёт сферы опыта. Выполняется для каждой подходящей цели.

- `xp` — Вход.

- `at` — Вход. До 18 значений.

- `name` — Вход. Передайте по имени.

- `gravity` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

[`GAME_SPAWN_XP_ORB`](../../resources/LLM.txt#L4743)

### `World.time`

`World.time → NUMBER`

Время суток в тиках, от 0 до 23999.

Точная форма — `Value.PLOT_TIME`.

[`PLOT_TIME`](../../resources/LLM.txt#L2707)

### `World.uniqueJoins`

`World.uniqueJoins → NUMBER`

Число уникальных посетителей за всё время.

Точная форма — `Value.PLOT_UNIQUE_JOINS`.

[`PLOT_UNIQUE_JOINS`](../../resources/LLM.txt#L2692)

### `World.variablesCount`

`World.variablesCount → NUMBER`

Число обычных переменных и списков в мире.

Точная форма — `Value.PLOT_VARIABLES_COUNT`.

[`PLOT_VARIABLES_COUNT`](../../resources/LLM.txt#L2697)

### `World.weather`

`World.weather(weather?: Weather, duration?: NUMBER, unit?: TimeUnit)`

Меняет погоду плота. Выполняется один раз, входы читаются по первой цели.

- `weather` — `Weather.CLEAR` — Ясно. По умолчанию. `Weather.RAIN` — Дождь. `Weather.THUNDERSTORM` — Гроза.

- `duration` — Вход. По умолчанию — 1000000.

- `unit` — Передайте по имени. `TimeUnit.TICKS` — Тики. По умолчанию. `TimeUnit.SECONDS` — Секунды. `TimeUnit.MINUTES` — Минуты.

[`GAME_WEATHER`](../../resources/LLM.txt#L5352)

### `World.weatherDuration`

`World.weatherDuration → NUMBER`

Сколько тиков осталось до смены погоды.

Точная форма — `Value.PLOT_WEATHER_DURATION`.

[`PLOT_WEATHER_DURATION`](../../resources/LLM.txt#L2712)

<a id="group-component"></a>

## component

### `component.equals`

`component.equals(objects?: ANY ×27)`

Проверяет совпадение значения с одним из вариантов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_EQUALS`](../../resources/LLM.txt#L7308)

### `component.exists`

`component.exists()`

Проверяет существование переменной по адресу. Проверяется первая цель. При пустой выборке условие даёт `true`.

[`IF_VARIABLE_EXIST`](../../resources/LLM.txt#L7389)

### `component.isType`

`component.isType(state?: MARKER)`

Проверяет тип текущего значения. Коллекции и вид сущности этим условием не проверяются. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `state` — `TEXT` — По умолчанию. `NUMBER` `LOCATION` `VECTOR` `POTION` `PARTICLE` `ITEM` `TEXT_COMPONENT`

[`IF_VARIABLE_TYPE_EQUALS`](../../resources/LLM.txt#L7544)

### `component.notEquals`

`component.notEquals(objects?: ANY ×27)`

Проверяет отсутствие совпадений. У целых игровых значений сравнение отличается от оператора `!=`. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_NOT_EQUALS`](../../resources/LLM.txt#L7320)

### `component.withClick`

`component.withClick(text: TEXT, action?: ClickAction) → COMPONENT`

Добавляет к текстовому компоненту действие по клику. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `text` — Вход.

- `action` — Передайте по имени. `ClickAction.SUGGEST` — По умолчанию. `ClickAction.OPEN_URL`

[`VARIABLE_SET_CLICK_EVENT_TO_TEXT_COMPONENT`](../../resources/LLM.txt#L6060)

### `component.withHover`

`component.withHover(text: TEXT) → COMPONENT`

Добавляет к текстовому компоненту содержимое при наведении. Выполняется для каждой подходящей цели.

- `text` — Вход.

[`VARIABLE_SET_HOVER_TO_TEXT_COMPONENT`](../../resources/LLM.txt#L6049)

<a id="group-dict"></a>

## dict

### `dict.clear`

`dict.clear(keys?: ANY ×9, values?: ANY ×9)`

Очищает коллекцию по текущему адресу или заменяет её указанным содержимым. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `keys` — Вход. До 9 значений.

- `values` — Вход. До 9 значений.

[`DICT_CREATE_OR_CLEAR`](../../resources/LLM.txt#L7028)

### `dict.copy`

`dict.copy() → MAP`

Записывает копию словаря в выходной адрес. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

[`DICT_COPY`](../../resources/LLM.txt#L7100)

### `dict.debugText`

`dict.debugText() → TEXT`

Записывает текстовое представление записей словаря. Выполняется для каждой подходящей цели.

[`DICT_TO_STRING`](../../resources/LLM.txt#L7122)

### `dict.entryAt`

`dict.entryAt(index: NUMBER) → { key?: ANY, value?: ANY }`

Читает ключ и значение на одной позиции словаря, начиная с 1. Выполняется для каждой подходящей цели. Пара в порядке словаря. Каждый запрошенный выход стоит одно чтение keyAt или valueAt. Выберите результаты слева от `=` по имени через `{…}` или по позиции через `[…]`.

- `index` — Вход. Позиции начинаются с 1.

[`DICT_VALUE_BY_INDEX`](../../resources/LLM.txt#L7157)

[`DICT_KEY_BY_INDEX`](../../resources/LLM.txt#L7145)

### `dict.equals`

`dict.equals(objects?: ANY ×27)`

Проверяет совпадение значения с одним из вариантов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_EQUALS`](../../resources/LLM.txt#L7308)

### `dict.exists`

`dict.exists()`

Проверяет существование переменной по адресу. Проверяется первая цель. При пустой выборке условие даёт `true`.

[`IF_VARIABLE_EXIST`](../../resources/LLM.txt#L7389)

### `dict.fromLists`

`dict.fromLists(keysList?: LIST, valuesList?: LIST)`

Заполняет словарь попарно из списков ключей и значений. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `keysList` — Вход.

- `valuesList` — Вход.

[`DICT_FROM_LISTS`](../../resources/LLM.txt#L7132)

### `dict.get`

`dict.get(key?: ANY) → ANY`

Читает значение по точному ключу с учётом регистра. При промахе записывает число 0. Вложенная коллекция может разделять содержимое с исходной. Выполняется для каждой подходящей цели.

- `key` — Вход. Точное имя ключа. Прописные и строчные буквы различаются.

[`DICT_GET_BY_KEY`](../../resources/LLM.txt#L7050)

### `dict.hasKey`

`dict.hasKey(key?: ANY)`

Проверяет наличие ключа в словаре. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `key` — Вход.

[`IF_VARIABLE_DICT_HAS_KEY`](../../resources/LLM.txt#L7557)

### `dict.isType`

`dict.isType(state?: MARKER)`

Проверяет тип текущего значения. Коллекции и вид сущности этим условием не проверяются. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `state` — `TEXT` — По умолчанию. `NUMBER` `LOCATION` `VECTOR` `POTION` `PARTICLE` `ITEM` `TEXT_COMPONENT`

[`IF_VARIABLE_TYPE_EQUALS`](../../resources/LLM.txt#L7544)

### `dict.keyAt`

`dict.keyAt(index?: NUMBER) → ANY`

Читает ключ по позиции в порядке словаря. Ключ может быть предметом. Выполняется для каждой подходящей цели. При промахе записывает 0.

- `index` — Вход. Позиции начинаются с 1.

[`DICT_KEY_BY_INDEX`](../../resources/LLM.txt#L7145)

### `dict.keys`

`dict.keys() → list<unknown>`

Записывает ключи словаря в список. Выполняется для каждой подходящей цели.

[`DICT_KEYS`](../../resources/LLM.txt#L7078)

### `dict.keysByValue`

`dict.keysByValue(value: ANY) → list<unknown>`

Собирает в список ключи, у которых совпало значение. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

- `value` — Вход.

[`DICT_KEYS_BY_VALUE`](../../resources/LLM.txt#L7169)

### `dict.merge`

`dict.merge(mergedDict?: MAP)`

Добавляет записи других словарей в исходный словарь. Выполняется для каждой подходящей цели.

- `mergedDict` — Вход.

[`DICT_MERGE`](../../resources/LLM.txt#L7111)

### `dict.notEquals`

`dict.notEquals(objects?: ANY ×27)`

Проверяет отсутствие совпадений. У целых игровых значений сравнение отличается от оператора `!=`. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_NOT_EQUALS`](../../resources/LLM.txt#L7320)

### `dict.put`

`dict.put(key: ANY, value: ANY)`

Записывает значение по ключу в словаре. Целое число 7 и текст «7» совпадают. Предмет сохраняет свой тип. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `key` — Вход.

- `value` — Вход.

[`DICT_PUT`](../../resources/LLM.txt#L7041)

### `dict.randomEntry`

`dict.randomEntry() → { key?: ANY, value?: ANY }`

Читает ключ и значение одной случайной записи. У пустого словаря оба выхода сохраняют прежние значения. Выполняется для каждой подходящей цели. Выберите результаты слева от `=` по имени через `{…}` или по позиции через `[…]`.

[`DICT_RANDOM_ENTRY`](../../resources/CP28.txt#L71)

### `dict.remove`

`dict.remove(key?: ANY)`

Удаляет запись по ключу из словаря. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `key` — Вход.

[`DICT_REMOVE_BY_KEY`](../../resources/LLM.txt#L7062)

### `dict.replace`

`dict.replace(key: ANY, value: ANY) → ANY`

Заменяет значение существующего ключа. При присваивании возвращает прежнее значение. Если ключ отсутствует, словарь и переменная результата остаются без изменений. Выполняется для каждой подходящей цели.

- `key` — Вход.

- `value` — Вход.

[`DICT_REPLACE`](../../resources/CP28.txt#L61)

### `dict.reverse`

`dict.reverse() → MAP`

Разворачивает порядок записей, сохраняя пары. Без присваивания изменяет исходный словарь. При присваивании пишет в указанный адрес. Выполняется для каждой подходящей цели.

[`DICT_REVERSE`](../../resources/CP28.txt#L80)

### `dict.shuffle`

`dict.shuffle() → MAP`

Перемешивает записи, сохраняя пары. Без присваивания изменяет исходный словарь. При присваивании пишет в указанный адрес. Выполняется для каждой подходящей цели.

[`DICT_SHUFFLE`](../../resources/CP28.txt#L88)

### `dict.size`

`dict.size() → NUMBER`

Записывает число записей словаря. Выполняется для каждой подходящей цели. При промахе записывает 0.

[`DICT_SIZE`](../../resources/LLM.txt#L7070)

### `dict.sort`

`dict.sort(by?: DictOrder, order?: SortOrder) → MAP`

Сортирует коллекцию по тому же адресу. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

- `by` — Передайте по имени. `DictOrder.KEY` — По ключу. По умолчанию. `DictOrder.VALUE` — По значению.

- `order` — Передайте по имени. `SortOrder.ASCENDING` — По возрастанию. По умолчанию. `SortOrder.DESCENDING` — По убыванию.

[`DICT_SORT`](../../resources/LLM.txt#L7181)

### `dict.sorted`

`dict.sorted(by?: DictOrder, order?: SortOrder) → MAP`

Записывает словарь с новым порядком записей. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

- `by` — Передайте по имени. `DictOrder.KEY` — По ключу. По умолчанию. `DictOrder.VALUE` — По значению.

- `order` — Передайте по имени. `SortOrder.ASCENDING` — По возрастанию. По умолчанию. `SortOrder.DESCENDING` — По убыванию.

[`DICT_SORT`](../../resources/LLM.txt#L7181)

### `dict.valueAt`

`dict.valueAt(index?: NUMBER) → ANY`

Читает значение по позиции в порядке словаря. Выполняется для каждой подходящей цели. При промахе записывает 0.

- `index` — Вход. Позиции начинаются с 1.

[`DICT_VALUE_BY_INDEX`](../../resources/LLM.txt#L7157)

### `dict.values`

`dict.values() → LIST`

Записывает значения словаря в список. Выполняется для каждой подходящей цели.

[`DICT_VALUES`](../../resources/LLM.txt#L7089)

### `dict.valuesAt`

`dict.valuesAt(indexes: NUMBER ×16, default?: ANY) → [ variables: ANY ×16 ]`

Читает до 16 значений по позициям записей с единицы. При промахе, пропуске индекса или нехватке индексов записывает default или 0. Лишние индексы игнорируются. Выполняется для каждой подходящей цели. Вложенный список разделяет содержимое с источником. Числовой промах сохраняет старый список под тем же именем. Все промахи за один вызов получают один и тот же список, если он передан в `default`. Слева от `=` укажите до 16 позиций в `[…]`. Пропуск `_` занимает одну позицию.

- `indexes` — Вход. До 16 значений.

- `default` — Вход. Передайте по имени. По умолчанию — 0.

[`DICT_GET_VALUES_BY_INDEX`](../../resources/CP28.txt#L30)

<a id="group-entityType"></a>

## entityType

### `entityType.equals`

`entityType.equals(objects?: ANY ×27)`

Проверяет совпадение значения с одним из вариантов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_EQUALS`](../../resources/LLM.txt#L7308)

### `entityType.exists`

`entityType.exists()`

Проверяет существование переменной по адресу. Проверяется первая цель. При пустой выборке условие даёт `true`.

[`IF_VARIABLE_EXIST`](../../resources/LLM.txt#L7389)

### `entityType.isType`

`entityType.isType(state?: MARKER)`

Проверяет тип текущего значения. Коллекции и вид сущности этим условием не проверяются. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `state` — `TEXT` — По умолчанию. `NUMBER` `LOCATION` `VECTOR` `POTION` `PARTICLE` `ITEM` `TEXT_COMPONENT`

[`IF_VARIABLE_TYPE_EQUALS`](../../resources/LLM.txt#L7544)

### `entityType.notEquals`

`entityType.notEquals(objects?: ANY ×27)`

Проверяет отсутствие совпадений. У целых игровых значений сравнение отличается от оператора `!=`. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_NOT_EQUALS`](../../resources/LLM.txt#L7320)

<a id="group-item"></a>

## item

### `item.addEnchantment`

`item.addEnchantment(enchant: TEXT, level?: NUMBER) → ITEM`

Добавляет зачарование с указанным уровнем. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `enchant` — Вход. Принимает идентификатор Minecraft.

- `level` — Вход. По умолчанию — 1.

[`VARIABLE_ADD_ENCHANTMENT`](../../resources/LLM.txt#L5706)

### `item.amount`

`item.amount() → NUMBER`

Читает количество предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

[`VARIABLE_GET_VALUE_FROM_ITEM`](../../resources/LLM.txt#L5555) · `state=2`

### `item.appendLore`

`item.appendLore(lore?: TEXT) → ITEM`

Добавляет строки к описанию предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `lore` — Вход.

[`VARIABLE_ADD_ITEM_LORE`](../../resources/LLM.txt#L5642)

### `item.bookPage`

`item.bookPage(page?: NUMBER) → TEXT`

Читает текст страницы книги. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `page` — Вход.

[`VARIABLE_GET_BOOK_PAGE`](../../resources/LLM.txt#L5664)

### `item.color`

`item.color() → TEXT`

Читает цвет предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

[`VARIABLE_GET_COLOR_OF_ITEM`](../../resources/LLM.txt#L5730)

### `item.damage`

`item.damage() → NUMBER`

Читает повреждение предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

[`VARIABLE_GET_VALUE_FROM_ITEM`](../../resources/LLM.txt#L5555) · `state=1`

### `item.equals`

`item.equals(objects?: ANY ×27)`

Проверяет совпадение значения с одним из вариантов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_EQUALS`](../../resources/LLM.txt#L7308)

### `item.exists`

`item.exists()`

Проверяет существование переменной по адресу. Проверяется первая цель. При пустой выборке условие даёт `true`.

[`IF_VARIABLE_EXIST`](../../resources/LLM.txt#L7389)

### `item.getProperty`

`item.getProperty(property?: ItemProperty) → ANY`

Читает имя, повреждение или количество в зависимости от выбранного свойства. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `property` — Передайте по имени. `ItemProperty.NAME` — Имя предмета. По умолчанию. `ItemProperty.DURABILITY` — Повреждение предмета. `ItemProperty.AMOUNT` — Количество в стопке.

[`VARIABLE_GET_VALUE_FROM_ITEM`](../../resources/LLM.txt#L5555)

### `item.getTag`

`item.getTag(key?: TEXT, path?: TEXT, default?: ANY) → ANY`

Читает значение пользовательской метки предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `key` — Вход.

- `path` — Вход.

- `default` — Вход.

[`VARIABLE_GET_CUSTOM_TAG`](../../resources/LLM.txt#L5795)

### `item.hasEnchantment`

`item.hasEnchantment(enchantment?: TEXT, level?: NUMBER)`

Проверяет наличие зачарования у предмета. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `enchantment` — Вход. Принимает идентификатор Minecraft.

- `level` — Вход.

[`IF_VARIABLE_ITEM_HAS_ENCHANTMENT`](../../resources/LLM.txt#L7495)

### `item.hasTag`

`item.hasTag(key?: TEXT, value?: TEXT, path?: TEXT, type?: TagType)`

Проверяет наличие пользовательской метки. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `key` — Вход.

- `value` — Вход.

- `path` — Вход.

- `type` — Передайте по имени. `TagType.TEXT` — Текстовая метка. По умолчанию. `TagType.NUMBER` — Числовая метка.

[`IF_VARIABLE_ITEM_HAS_CUSTOM_TAG`](../../resources/LLM.txt#L7508)

### `item.isBlock`

`item.isBlock()`

Проверяет, представляет ли предмет блок. Проверяется первая цель. При пустой выборке условие даёт `true`.

[`IF_VARIABLE_ITEM_IS_BLOCK`](../../resources/LLM.txt#L7484)

### `item.isSolid`

`item.isSolid()`

Проверяет, представляет ли предмет твёрдый блок. Проверяется первая цель. При пустой выборке условие даёт `true`.

[`IF_VARIABLE_ITEM_IS_SOLID`](../../resources/LLM.txt#L7473)

### `item.isType`

`item.isType(state?: MARKER)`

Проверяет тип текущего значения. Коллекции и вид сущности этим условием не проверяются. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `state` — `TEXT` — По умолчанию. `NUMBER` `LOCATION` `VECTOR` `POTION` `PARTICLE` `ITEM` `TEXT_COMPONENT`

[`IF_VARIABLE_TYPE_EQUALS`](../../resources/LLM.txt#L7544)

### `item.itemEquals`

`item.itemEquals(items?: ITEM ×18, ignoreAmount?: boolean, ignoreDurability?: boolean, ignoreName?: boolean, ignoreLore?: boolean, ignoreMetadata?: boolean, ignoreEnchantments?: boolean, ignoreMaterial?: boolean, ignoreFlags?: boolean)`

Сравнивает предмет с образцами с учётом флагов сравнения. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `items` — Вход. До 18 значений.

- `ignoreAmount` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreDurability` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreName` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreLore` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreMetadata` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreEnchantments` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreMaterial` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreFlags` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_VARIABLE_EQUALS_ITEM`](../../resources/LLM.txt#L7524)

### `item.lore`

`item.lore() → list<text>`

Читает строки описания предмета в список. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

[`VARIABLE_GET_ITEM_LORE`](../../resources/LLM.txt#L5589)

### `item.material`

`item.material() → TEXT`

Читает идентификатор материала предмета. Выполняется для каждой подходящей цели. При промахе записывает `AIR`.

[`VARIABLE_GET_ITEM_TYPE`](../../resources/LLM.txt#L5579)

### `item.name`

`item.name() → TEXT`

Читает имя предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

[`VARIABLE_GET_VALUE_FROM_ITEM`](../../resources/LLM.txt#L5555) · `state=0`

### `item.notEquals`

`item.notEquals(objects?: ANY ×27)`

Проверяет отсутствие совпадений. У целых игровых значений сравнение отличается от оператора `!=`. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_NOT_EQUALS`](../../resources/LLM.txt#L7320)

### `item.removeEnchantment`

`item.removeEnchantment(enchant: TEXT) → ITEM`

Удаляет указанное зачарование. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `enchant` — Вход. Принимает идентификатор Minecraft.

[`VARIABLE_REMOVE_ENCHANTMENT`](../../resources/LLM.txt#L5719)

### `item.removeLoreLine`

`item.removeLoreLine(index?: NUMBER) → ITEM`

Удаляет указанную строку описания. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `index` — Вход. По умолчанию — 1.

[`VARIABLE_REMOVE_ITEM_LORE_LINE`](../../resources/LLM.txt#L5653)

### `item.withAmount`

`item.withAmount(amount?: NUMBER) → ITEM`

Задаёт количество предметов в стопке. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `amount` — Вход. Диапазон 0…6400. По умолчанию — 1.

[`VARIABLE_SET_ITEM_AMOUNT`](../../resources/LLM.txt#L5600)

### `item.withBookPage`

`item.withBookPage(text?: TEXT, page?: NUMBER) → ITEM`

Меняет текст страницы книги. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `text` — Вход.

- `page` — Вход.

[`VARIABLE_SET_BOOK_PAGE`](../../resources/LLM.txt#L5693)

### `item.withColor`

`item.withColor(color: TEXT) → ITEM`

Меняет цвет предмета, который можно окрашивать. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `color` — Вход.

[`VARIABLE_SET_COLOR_OF_ITEM`](../../resources/LLM.txt#L5741)

### `item.withDurability`

`item.withDurability(durability?: NUMBER) → ITEM`

Меняет значение прочности или повреждения предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `durability` — Вход. Диапазон 0…32767. По умолчанию — 0.

[`VARIABLE_SET_ITEM_DURABILITY`](../../resources/LLM.txt#L5609)

### `item.withFlags`

`item.withFlags(enchantments?: ItemFlag, attributes?: ItemFlag, unbreakable?: ItemFlag, potionEffects?: ItemFlag, destroys?: ItemFlag, placedOn?: ItemFlag) → ITEM`

Меняет флаги отображения свойств предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `enchantments` — Передайте по имени. `ItemFlag.HIDE` — Скрыть. По умолчанию. `ItemFlag.KEEP` — Сохранить. `ItemFlag.SHOW` — Показать.

- `attributes` — Передайте по имени. `ItemFlag.HIDE` — Скрыть. По умолчанию. `ItemFlag.KEEP` — Сохранить. `ItemFlag.SHOW` — Показать.

- `unbreakable` — Передайте по имени. `ItemFlag.HIDE` — Скрыть. По умолчанию. `ItemFlag.KEEP` — Сохранить. `ItemFlag.SHOW` — Показать.

- `potionEffects` — Передайте по имени. `ItemFlag.HIDE` — Скрыть. По умолчанию. `ItemFlag.KEEP` — Сохранить. `ItemFlag.SHOW` — Показать.

- `destroys` — Передайте по имени. `ItemFlag.HIDE` — Скрыть. По умолчанию. `ItemFlag.KEEP` — Сохранить. `ItemFlag.SHOW` — Показать.

- `placedOn` — Передайте по имени. `ItemFlag.HIDE` — Скрыть. По умолчанию. `ItemFlag.KEEP` — Сохранить. `ItemFlag.SHOW` — Показать.

[`VARIABLE_SET_ITEM_FLAGS`](../../resources/LLM.txt#L5676)

### `item.withLore`

`item.withLore(lines: LIST) → ITEM`

Требуется известный при сборке предмет с компонентами JSON и до 256 известных строк без игровых подстановок. Метод заменяет всё описание предмета.

- `lines` — До 256 строк текста без переносов внутри строки. Пустой список задаёт пустое описание.

Вычисляется при сборке.

### `item.withLoreLine`

`item.withLoreLine(lore?: TEXT, line?: NUMBER) → ITEM`

Заменяет одну строку описания предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `lore` — Вход.

- `line` — Вход. Диапазон 1…256. По умолчанию — 1.

[`VARIABLE_SET_ITEM_LORE`](../../resources/LLM.txt#L5620)

### `item.withName`

`item.withName(name?: TEXT) → ITEM`

Задаёт пользовательское имя предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `name` — Вход.

[`VARIABLE_SET_ITEM_NAME`](../../resources/LLM.txt#L5633)

### `item.withoutTag`

`item.withoutTag(key: TEXT, path?: TEXT) → ITEM`

Удаляет пользовательскую метку предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `key` — Вход.

- `path` — Вход.

[`VARIABLE_DELETE_CUSTOM_TAG`](../../resources/LLM.txt#L5809)

### `item.withTag`

`item.withTag(key: TEXT, value: ANY, path?: TEXT, type?: TagType) → ITEM`

Добавляет или меняет пользовательскую метку предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `key` — Вход.

- `value` — Вход.

- `path` — Вход.

- `type` — Передайте по имени. `TagType.TEXT` — Текстовая метка. По умолчанию. `TagType.NUMBER` — Числовая метка.

[`VARIABLE_CREATE_CUSTOM_TAG`](../../resources/LLM.txt#L5777)

### `item.withType`

`item.withType(material: TEXT) → ITEM`

Создаёт вариант предмета с другим материалом. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `material` — Вход.

[`VARIABLE_SET_ITEM_TYPE`](../../resources/LLM.txt#L5568)

### `item.withUnbreakable`

`item.withUnbreakable(unbreakable?: boolean) → ITEM`

Задаёт признак неразрушимости предмета. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `unbreakable` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

[`VARIABLE_SET_UNBREAKABLE`](../../resources/LLM.txt#L5753)

<a id="group-list"></a>

## list

### `list.append`

`list.append(values?: ANY ×27)`

Добавляет значения в конец исходного списка. Если другие переменные ссылаются на него, они увидят изменения. Выполняется для каждой подходящей цели.

- `values` — Вход. До 27 значений.

[`LIST_APPEND`](../../resources/LLM.txt#L6886)

### `list.chunk`

`list.chunk(size: NUMBER) → LIST`

Делит список на части указанного размера. Задавай размер больше нуля. Неполная последняя часть сохраняется. Выполняется для каждой подходящей цели.

- `size` — Вход.

[`LIST_CHUNK`](../../resources/CP28.txt#L42)

### `list.clear`

`list.clear(values?: ANY ×27)`

Очищает коллекцию по текущему адресу или заменяет её указанным содержимым. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `values` — Вход. До 27 значений.

[`LIST_CREATE_OR_CLEAR`](../../resources/LLM.txt#L6831)

### `list.concat`

`list.concat(appendedList?: LIST)`

Дописывает элементы других списков в исходный список. Выполняется для каждой подходящей цели.

- `appendedList` — Вход.

[`LIST_CONCAT`](../../resources/LLM.txt#L6896)

### `list.contains`

`list.contains(value?: ANY)`

Проверяет, содержится ли значение в списке. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `value` — Вход.

[`IF_VARIABLE_LIST_CONTAINS`](../../resources/LLM.txt#L7579)

### `list.copy`

`list.copy() → LIST`

Записывает содержимое списка в выходной адрес. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

[`LIST_COPY`](../../resources/LLM.txt#L6907)

### `list.debugText`

`list.debugText() → TEXT`

Записывает текстовое представление элементов списка. Выполняется для каждой подходящей цели.

[`LIST_TO_STRING`](../../resources/LLM.txt#L6940)

### `list.distinct`

`list.distinct()`

Удаляет повторяющиеся элементы списка. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

[`LIST_DISTINCT`](../../resources/LLM.txt#L6987)

### `list.elementEquals`

`list.elementEquals(index?: NUMBER, values?: ANY ×27)`

Сравнивает элемент по позиции с заданным значением. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `index` — Вход.

- `values` — Вход. До 27 значений.

[`IF_VARIABLE_LIST_ELEMENT_EQUALS`](../../resources/LLM.txt#L7591)

### `list.equals`

`list.equals(objects?: ANY ×27)`

Проверяет совпадение значения с одним из вариантов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_EQUALS`](../../resources/LLM.txt#L7308)

### `list.exists`

`list.exists()`

Проверяет существование переменной по адресу. Проверяется первая цель. При пустой выборке условие даёт `true`.

[`IF_VARIABLE_EXIST`](../../resources/LLM.txt#L7389)

### `list.flatten`

`list.flatten(deep?: boolean) → LIST`

Раскрывает один уровень вложенных списков. При deep: true раскрывает все уровни. Выполняется для каждой подходящей цели.

- `deep` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`LIST_FLATTEN`](../../resources/CP28.txt#L51)

### `list.get`

`list.get(index?: NUMBER) → ANY`

Читает элемент по позиции с единицы. Дробная часть индекса отбрасывается. При промахе записывает число 0. Вложенная коллекция может разделять содержимое с исходной. Выполняется для каждой подходящей цели.

- `index` — Вход. Для последнего элемента непустого списка передайте его размер. Позиции начинаются с 1.

[`LIST_GET_BY_INDEX`](../../resources/LLM.txt#L6841)

### `list.getMany`

`list.getMany(indexes: NUMBER ×16, default?: ANY) → [ variables: ANY ×16 ]`

Читает до 16 элементов по индексам с единицы. При промахе, пропуске индекса или нехватке индексов записывает default или 0. Лишние индексы игнорируются. Выполняется для каждой подходящей цели. Вложенный список разделяет содержимое с источником. Числовой промах сохраняет старый список под тем же именем. Все промахи за один вызов получают один и тот же список, если он передан в `default`. Слева от `=` укажите до 16 позиций в `[…]`. Пропуск `_` занимает одну позицию.

- `indexes` — Вход. До 16 значений.

- `default` — Вход. Передайте по имени. По умолчанию — 0.

[`LIST_GET_VALUES`](../../resources/CP28.txt#L8)

### `list.indexOf`

`list.indexOf(value: ANY, last?: boolean) → NUMBER`

Ищет позицию элемента с единицы. При отсутствии записывает 0. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

- `value` — Вход.

- `last` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`LIST_INDEX_OF`](../../resources/LLM.txt#L6964)

### `list.insert`

`list.insert(index?: NUMBER, value: ANY)`

Вставляет элемент в указанную позицию списка. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `index` — Вход. Позиции начинаются с 1.

- `value` — Вход.

[`LIST_INSERT`](../../resources/LLM.txt#L6853)

### `list.isEmpty`

`list.isEmpty()`

Проверяет, пуст ли список. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

[`IF_VARIABLE_LIST_IS_EMPTY`](../../resources/LLM.txt#L7604)

### `list.isType`

`list.isType(state?: MARKER)`

Проверяет тип текущего значения. Коллекции и вид сущности этим условием не проверяются. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `state` — `TEXT` — По умолчанию. `NUMBER` `LOCATION` `VECTOR` `POTION` `PARTICLE` `ITEM` `TEXT_COMPONENT`

[`IF_VARIABLE_TYPE_EQUALS`](../../resources/LLM.txt#L7544)

### `list.notEquals`

`list.notEquals(objects?: ANY ×27)`

Проверяет отсутствие совпадений. У целых игровых значений сравнение отличается от оператора `!=`. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_NOT_EQUALS`](../../resources/LLM.txt#L7320)

### `list.random`

`list.random() → ANY`

Записывает случайный элемент. Если список пуст, запись пропускается и прежнее значение остаётся. Выполняется для каждой подходящей цели.

[`LIST_RANDOM`](../../resources/LLM.txt#L6977)

### `list.remove`

`list.remove(value: ANY, match?: RemoveMatch)`

Удаляет совпадающие значения из списка. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `value` — Вход.

- `match` — Передайте по имени. `RemoveMatch.FIRST` — Первое совпадение. По умолчанию. `RemoveMatch.LAST` — Последнее совпадение. `RemoveMatch.ALL` — Все совпадения.

[`LIST_REMOVE`](../../resources/LLM.txt#L6952)

### `list.removeAt`

`list.removeAt(index?: NUMBER)`

Удаляет элемент из указанной позиции списка. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `index` — Вход. Позиции начинаются с 1.

[`LIST_REMOVE_BY_INDEX`](../../resources/LLM.txt#L6876)

### `list.replace`

`list.replace(index?: NUMBER, value: ANY)`

Меняет элемент в заданной позиции списка. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `index` — Вход. Позиции начинаются с 1.

- `value` — Вход.

[`LIST_REPLACE_BY_INDEX`](../../resources/LLM.txt#L6864)

### `list.reverse`

`list.reverse() → LIST`

Разворачивает список. Без присваивания изменяет исходный список. При присваивании записывает результат по указанному адресу. Выполняется для каждой подходящей цели.

[`LIST_REVERSE`](../../resources/LLM.txt#L6996)

### `list.shuffle`

`list.shuffle() → LIST`

Перемешивает элементы списка. Без присваивания изменяет исходный список. При присваивании записывает результат по указанному адресу. Выполняется для каждой подходящей цели.

[`LIST_SHUFFLE`](../../resources/LLM.txt#L7005)

### `list.size`

`list.size() → NUMBER`

Записывает число элементов списка. Выполняется для каждой подходящей цели. При промахе записывает 0.

[`LIST_SIZE`](../../resources/LLM.txt#L6918)

### `list.sort`

`list.sort(order?: SortOrder) → LIST`

Сортирует коллекцию по тому же адресу. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

- `order` — Передайте по имени. `SortOrder.ASCENDING` — По возрастанию. По умолчанию. `SortOrder.DESCENDING` — По убыванию.

[`LIST_SORT`](../../resources/LLM.txt#L6926)

### `list.sorted`

`list.sorted(order?: SortOrder) → LIST`

Записывает отсортированный список. Допустимы списки чисел или списки текста. Смешанный список оставляет прежний выход. Выполняется для каждой подходящей цели.

- `order` — Передайте по имени. `SortOrder.ASCENDING` — По возрастанию. По умолчанию. `SortOrder.DESCENDING` — По убыванию.

[`LIST_SORT`](../../resources/LLM.txt#L6926)

### `list.sublist`

`list.sublist(fromIndex?: NUMBER, toIndex?: NUMBER, mode?: ListRange)`

Сохраняет или удаляет диапазон элементов списка по режиму. Выполняется для каждой подходящей цели.

- `fromIndex` — Вход.

- `toIndex` — Вход.

- `mode` — Передайте по имени. `ListRange.KEEP` — По умолчанию. `ListRange.REMOVE`

[`LIST_SUBLIST`](../../resources/LLM.txt#L7014)

### `list.unpack`

`list.unpack() → [ variables: ANY ×27 ]`

Записывает до 27 элементов по порядку. Пропуск _ сохраняет позицию. Для недостающих элементов записывает 0. Выполняется для каждой подходящей цели. При промахе записывает 0. Вложенный список разделяет содержимое с источником. Числовой промах сохраняет старый список под тем же именем. Слева от `=` укажите до 27 позиций в `[…]`. Пропуск `_` занимает одну позицию.

[`LIST_UNPACK`](../../resources/CP28.txt#L20)

<a id="group-location"></a>

## location

### `location.blockItem`

`location.blockItem() → ITEM`

Читает блок по координатам как предмет. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

[`VARIABLE_GET_BLOCK_FROM_LOCATION`](../../resources/LLM.txt#L6535)

### `location.centerTo`

`location.centerTo(location2: LOCATION) → LOCATION`

Вычисляет середину между двумя локациями. Выполняется для каждой подходящей цели.

- `location2` — Вход.

[`VARIABLE_GET_CENTER_OF_REGION`](../../resources/LLM.txt#L6561)

### `location.coordinate`

`location.coordinate(axis?: LocationAxis) → NUMBER`

Читает одну координату или угол локации. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `axis` — Передайте по имени. `LocationAxis.X` — По умолчанию. `LocationAxis.Y` `LocationAxis.Z` `LocationAxis.YAW` `LocationAxis.PITCH`

[`VARIABLE_GET_VALUE_FROM_LOC`](../../resources/LLM.txt#L6432)

### `location.direction`

`location.direction() → VECTOR`

Вычисляет вектор взгляда по углам локации. Выполняется для каждой подходящей цели.

[`VARIABLE_GET_DIRECTION_OF_LOCATION`](../../resources/LLM.txt#L6504)

### `location.distance`

`location.distance(to: LOCATION) → NUMBER`

Измеряет расстояние между локациями в блоках. Выполняется для каждой подходящей цели.

- `to` — Вход.

[`VARIABLE_LOCATIONS_DISTANCE`](../../resources/LLM.txt#L6478)

### `location.equals`

`location.equals(objects?: ANY ×27)`

Проверяет совпадение значения с одним из вариантов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_EQUALS`](../../resources/LLM.txt#L7308)

### `location.exists`

`location.exists()`

Проверяет существование переменной по адресу. Проверяется первая цель. При пустой выборке условие даёт `true`.

[`IF_VARIABLE_EXIST`](../../resources/LLM.txt#L7389)

### `location.inRegion`

`location.inRegion(region?: REGION, loc1?: LOCATION, loc2?: LOCATION)`

Проверяет, входит ли локация в указанную область. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `region` — Два угла через `region(first, second)`.

- `loc1` — Вход. Передайте по имени.

- `loc2` — Вход. Передайте по имени.

[`IF_VARIABLE_LOC_IN_RANGE`](../../resources/LLM.txt#L7399)

### `location.isType`

`location.isType(state?: MARKER)`

Проверяет тип текущего значения. Коллекции и вид сущности этим условием не проверяются. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `state` — `TEXT` — По умолчанию. `NUMBER` `LOCATION` `VECTOR` `POTION` `PARTICLE` `ITEM` `TEXT_COMPONENT`

[`IF_VARIABLE_TYPE_EQUALS`](../../resources/LLM.txt#L7544)

### `location.lookAt`

`location.lookAt(location2: LOCATION) → LOCATION`

Поворачивает локацию в сторону другой точки. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `location2` — Вход.

[`VARIABLE_TURN_LOCATION_TO_ANOTHER_LOCATION`](../../resources/LLM.txt#L6523)

### `location.notEquals`

`location.notEquals(objects?: ANY ×27)`

Проверяет отсутствие совпадений. У целых игровых значений сравнение отличается от оператора `!=`. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_NOT_EQUALS`](../../resources/LLM.txt#L7320)

### `location.offset`

`location.offset(x?: NUMBER, y?: NUMBER, z?: NUMBER, yaw?: NUMBER, pitch?: NUMBER, yawMode?: UpdateMode, pitchMode?: UpdateMode) → LOCATION`

Сдвигает локацию по указанным осям. Незаполненные координаты сохраняются. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `x` — Вход.

- `y` — Вход.

- `z` — Вход.

- `yaw` — Вход. Передайте по имени.

- `pitch` — Вход. Передайте по имени.

- `yawMode` — Передайте по имени. `UpdateMode.SET` — Заменить значение. По умолчанию. `UpdateMode.ADD` — Прибавить к текущему значению.

- `pitchMode` — Передайте по имени. `UpdateMode.SET` — Заменить значение. По умолчанию. `UpdateMode.ADD` — Прибавить к текущему значению.

[`VARIABLE_SET_LOCATION_VALUES`](../../resources/LLM.txt#L6456) · `xState=1`, `yState=1`, `zState=1`

### `location.perlinNoise`

`location.perlinNoise(seed?: NUMBER, frequency?: NUMBER, octaves?: NUMBER, lacunarity?: NUMBER, persistence?: NUMBER, normalized?: boolean) → NUMBER`

Вычисляет шум Перлина в точке. Выполняется для каждой подходящей цели.

- `seed` — Вход.

- `frequency` — Вход. По умолчанию — 0.01.

- `octaves` — Вход. Диапазон 1…9. По умолчанию — 4.

- `lacunarity` — Вход. По умолчанию — 2.

- `persistence` — Вход. По умолчанию — 0.5.

- `normalized` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

[`VARIABLE_PERLINE_NOISE`](../../resources/LLM.txt#L6352)

### `location.randomTo`

`location.randomTo(location2: LOCATION, keepDecimals?: boolean) → LOCATION`

Выбирает случайную локацию между двумя углами области. Выполняется для каждой подходящей цели.

- `location2` — Вход.

- `keepDecimals` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`VARIABLE_GET_RANDOM_LOCATION_FROM_REGION`](../../resources/LLM.txt#L6548)

### `location.rayTrace`

`location.rayTrace(width?: NUMBER, length?: NUMBER, entities?: LIST, blocks?: BLOCK ×18, collision?: RayCollision, ignorePassable?: boolean, ignoreFluids?: boolean) → { block?: LOCATION, face?: TEXT, uuid?: TEXT, hit?: LOCATION }`

Пускает луч из локации. Записывает выбранные выходы попадания, отсутствующий результат записывает пустым. Выполняется для каждой подходящей цели. Выберите результаты слева от `=` по имени через `{…}` или по позиции через `[…]`.

- `width` — Вход. Диапазон 0…8. По умолчанию — 0.

- `length` — Вход. По умолчанию — 10.

- `entities` — Вход.

- `blocks` — Вход. До 18 значений.

- `collision` — Передайте по имени. `RayCollision.BLOCKS_AND_ENTITIES` — Блоки и сущности. По умолчанию. `RayCollision.BLOCKS` — Только блоки. `RayCollision.ENTITIES` — Только сущности.

- `ignorePassable` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreFluids` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`VARIABLE_GET_RESULT_OF_RAY_TRACE`](../../resources/LLM.txt#L5523)

### `location.rounded`

`location.rounded(keepRotation?: boolean, axes?: RoundAxes, to?: BlockPoint) → LOCATION`

Привязывает координаты к углу или центру блока. Выполняется для каждой подходящей цели.

- `keepRotation` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

- `axes` — Передайте по имени. `RoundAxes.XYZ` — Все оси. По умолчанию. `RoundAxes.XZ` — Горизонтальные оси. `RoundAxes.Y` — Вертикальная ось.

- `to` — Передайте по имени. `BlockPoint.CENTER` — Центр блока. По умолчанию. `BlockPoint.CORNER` — Угол блока.

[`VARIABLE_ROUND_LOCATION`](../../resources/LLM.txt#L6489)

### `location.simplexNoise`

`location.simplexNoise(seed?: NUMBER, frequency?: NUMBER, octaves?: NUMBER, lacunarity?: NUMBER, persistence?: NUMBER, normalized?: boolean) → NUMBER`

Вычисляет симплексный шум в точке. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `seed` — Вход.

- `frequency` — Вход. По умолчанию — 0.01.

- `octaves` — Вход. Диапазон 1…9. По умолчанию — 4.

- `lacunarity` — Вход. По умолчанию — 2.

- `persistence` — Вход. По умолчанию — 0.5.

- `normalized` — Передайте по имени. `true` — Включить. По умолчанию. `false` — Выключить.

[`VARIABLE_SIMPLEX_NOISE`](../../resources/LLM.txt#L6367)

### `location.unpack`

`location.unpack() → { x?: NUMBER, y?: NUMBER, z?: NUMBER, yaw?: NUMBER, pitch?: NUMBER }`

Раскладывает координаты и углы по указанным выходным переменным. Выполняется для каждой подходящей цели. Выберите результаты слева от `=` по имени через `{…}` или по позиции через `[…]`.

[`VARIABLE_GET_COORDINATES_OF_LOCATION`](../../resources/LLM.txt#L6442)

### `location.vectorTo`

`location.vectorTo(to: LOCATION) → VECTOR`

Вычисляет вектор от первой локации ко второй. Выполняется для каждой подходящей цели.

- `to` — Вход.

[`VARIABLE_CREATE_VECTOR_BETWEEN_LOCATIONS`](../../resources/LLM.txt#L6582)

### `location.voronoiNoise`

`location.voronoiNoise(noiseKey?: NUMBER, noiseFrequency?: NUMBER, displacement?: NUMBER, cellValueOnly?: boolean) → NUMBER`

Вычисляет шум Вороного в точке. Выполняется для каждой подходящей цели.

- `noiseKey` — Вход.

- `noiseFrequency` — Вход. По умолчанию — 0.01.

- `displacement` — Вход. По умолчанию — 4.

- `cellValueOnly` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`VARIABLE_VORONOI_NOISE`](../../resources/LLM.txt#L6384)

### `location.withCoordinates`

`location.withCoordinates(yaw?: NUMBER, pitch?: NUMBER, x?: NUMBER, y?: NUMBER, z?: NUMBER, yawMode?: UpdateMode, pitchMode?: UpdateMode, xMode?: UpdateMode, yMode?: UpdateMode, zMode?: UpdateMode) → LOCATION`

Меняет указанные компоненты локации. Остальные компоненты сохраняются. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `yaw` — Вход.

- `pitch` — Вход.

- `x` — Вход.

- `y` — Вход.

- `z` — Вход.

- `yawMode` — Передайте по имени. `UpdateMode.SET` — Заменить значение. По умолчанию. `UpdateMode.ADD` — Прибавить к текущему значению.

- `pitchMode` — Передайте по имени. `UpdateMode.SET` — Заменить значение. По умолчанию. `UpdateMode.ADD` — Прибавить к текущему значению.

- `xMode` — Передайте по имени. `UpdateMode.SET` — Заменить значение. По умолчанию. `UpdateMode.ADD` — Прибавить к текущему значению.

- `yMode` — Передайте по имени. `UpdateMode.SET` — Заменить значение. По умолчанию. `UpdateMode.ADD` — Прибавить к текущему значению.

- `zMode` — Передайте по имени. `UpdateMode.SET` — Заменить значение. По умолчанию. `UpdateMode.ADD` — Прибавить к текущему значению.

[`VARIABLE_SET_LOCATION_VALUES`](../../resources/LLM.txt#L6456)

### `location.withDirection`

`location.withDirection(vector: VECTOR) → LOCATION`

Поворачивает локацию вдоль вектора, сохраняя позицию. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `vector` — Вход.

[`VARIABLE_SET_DIRECTION_OF_LOCATION`](../../resources/LLM.txt#L6512)

<a id="group-number"></a>

## number

### `number.abs`

`number.abs() → NUMBER`

Вычисляет модуль числа. Выполняется для каждой подходящей цели.

[`VARIABLE_ABSOLUTE`](../../resources/LLM.txt#L6194)

### `number.acos`

`number.acos() → NUMBER`

Вычисляет арккосинус числа. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

[`VARIABLE_ACOS`](../../resources/LLM.txt#L6270)

### `number.add`

`number.add(numbers?: NUMBER ×27) → NUMBER`

Складывает число с переданными слагаемыми. Выполняется для каждой подходящей цели.

- `numbers` — Вход. До 27 значений.

[`VARIABLE_SUM`](../../resources/LLM.txt#L6087)

### `number.asin`

`number.asin() → NUMBER`

Вычисляет арксинус числа. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

[`VARIABLE_ASIN`](../../resources/LLM.txt#L6259)

### `number.atan`

`number.atan() → NUMBER`

Вычисляет арктангенс числа. Выполняется для каждой подходящей цели.

[`VARIABLE_ATAN`](../../resources/LLM.txt#L6280)

### `number.between`

`number.between(num1?: NUMBER, num2?: NUMBER, includeLower?: boolean, includeUpper?: boolean)`

Проверяет, попадает ли число между границами. Границы могут быть открытыми или закрытыми. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `num1` — Вход.

- `num2` — Вход.

- `includeLower` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `includeUpper` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_VARIABLE_COMPARE_NUMBER`](../../resources/LLM.txt#L7345)

### `number.cos`

`number.cos() → NUMBER`

Вычисляет косинус угла. Выполняется для каждой подходящей цели.

[`VARIABLE_COS`](../../resources/LLM.txt#L6231)

### `number.decrement`

`number.decrement(number?: NUMBER)`

Вычитает число из переменной. Выполняется для каждой подходящей цели.

- `number` — Вход. По умолчанию — 1.

[`VARIABLE_DECREMENT`](../../resources/LLM.txt#L6156)

### `number.degrees`

`number.degrees() → NUMBER`

Переводит радианы в градусы. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

[`VARIABLE_DEGREES`](../../resources/LLM.txt#L6288)

### `number.divide`

`number.divide(numbers?: NUMBER ×27) → NUMBER`

Делит число на переданные делители по порядку. Выполняется для каждой подходящей цели.

- `numbers` — Вход. До 27 значений.

[`VARIABLE_QUOTIENT`](../../resources/LLM.txt#L6118)

### `number.equals`

`number.equals(objects?: ANY ×27)`

Проверяет совпадение значения с одним из вариантов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_EQUALS`](../../resources/LLM.txt#L7308)

### `number.exists`

`number.exists()`

Проверяет существование переменной по адресу. Проверяется первая цель. При пустой выборке условие даёт `true`.

[`IF_VARIABLE_EXIST`](../../resources/LLM.txt#L7389)

### `number.exp`

`number.exp() → NUMBER`

Возводит число e в заданную степень. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

[`VARIABLE_EXP`](../../resources/LLM.txt#L6332)

### `number.increment`

`number.increment(number?: NUMBER)`

Прибавляет число к переменной. Отсутствующее значение считается нулём. Выполняется для каждой подходящей цели.

- `number` — Вход. По умолчанию — 1.

[`VARIABLE_INCREMENT`](../../resources/LLM.txt#L6143)

### `number.isType`

`number.isType(state?: MARKER)`

Проверяет тип текущего значения. Коллекции и вид сущности этим условием не проверяются. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `state` — `TEXT` — По умолчанию. `NUMBER` `LOCATION` `VECTOR` `POTION` `PARTICLE` `ITEM` `TEXT_COMPONENT`

[`IF_VARIABLE_TYPE_EQUALS`](../../resources/LLM.txt#L7544)

### `number.log`

`number.log() → NUMBER`

Вычисляет натуральный логарифм. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

[`VARIABLE_LOG`](../../resources/LLM.txt#L6298)

### `number.logBase`

`number.logBase(base?: NUMBER) → NUMBER`

Вычисляет логарифм по заданному основанию. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `base` — Вход. По умолчанию — 0.

[`VARIABLE_COMMON_LOG`](../../resources/LLM.txt#L6309)

### `number.max`

`number.max(num2?: NUMBER) → NUMBER`

Выбирает большее из чисел. Выполняется для каждой подходящей цели.

- `num2` — Вход. По умолчанию — 0.

[`VARIABLE_MAX`](../../resources/LLM.txt#L6211)

### `number.min`

`number.min(num2?: NUMBER) → NUMBER`

Выбирает меньшее из чисел. Выполняется для каждой подходящей цели.

- `num2` — Вход. По умолчанию — 0.

[`VARIABLE_MIN`](../../resources/LLM.txt#L6202)

### `number.multiply`

`number.multiply(numbers: NUMBER ×27) → NUMBER`

Умножает число на переданные множители. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `numbers` — Вход. До 27 значений.

[`VARIABLE_PRODUCT`](../../resources/LLM.txt#L6107)

### `number.notEquals`

`number.notEquals(objects?: ANY ×27)`

Проверяет отсутствие совпадений. У целых игровых значений сравнение отличается от оператора `!=`. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_NOT_EQUALS`](../../resources/LLM.txt#L7320)

### `number.pow`

`number.pow(degree?: NUMBER) → NUMBER`

Возводит число в степень. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `degree` — Вход. По умолчанию — 0.

[`VARIABLE_POW`](../../resources/LLM.txt#L6220)

### `number.radians`

`number.radians() → NUMBER`

Переводит градусы в радианы. Выполняется для каждой подходящей цели.

[`VARIABLE_RADIANS`](../../resources/LLM.txt#L6342)

### `number.remainder`

`number.remainder(divisor?: NUMBER) → NUMBER`

Записывает остаток от деления. Выполняется для каждой подходящей цели.

- `divisor` — Вход. По умолчанию — 0.

[`VARIABLE_REMAINDER`](../../resources/LLM.txt#L6130)

### `number.round`

`number.round(scale?: NUMBER, mode?: Rounding) → NUMBER`

Округляет число с заданной точностью и режимом. Выполняется для каждой подходящей цели.

- `scale` — Вход. Диапазон -10…10.

- `mode` — Передайте по имени. `Rounding.HALF_UP` — По умолчанию. `Rounding.DOWN` `Rounding.UP`

[`VARIABLE_ROUND`](../../resources/LLM.txt#L6181)

### `number.sin`

`number.sin() → NUMBER`

Вычисляет синус угла. Выполняется для каждой подходящей цели.

[`VARIABLE_SIN`](../../resources/LLM.txt#L6241)

### `number.sqrt`

`number.sqrt() → NUMBER`

Вычисляет квадратный корень. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

[`VARIABLE_SQRT`](../../resources/LLM.txt#L6322)

### `number.subtract`

`number.subtract(numbers?: NUMBER ×27) → NUMBER`

Вычитает переданные числа по порядку. Выполняется для каждой подходящей цели.

- `numbers` — Вход. До 27 значений.

[`VARIABLE_DIFFERENCE`](../../resources/LLM.txt#L6098)

### `number.tan`

`number.tan() → NUMBER`

Вычисляет тангенс угла. Выполняется для каждой подходящей цели.

[`VARIABLE_TAN`](../../resources/LLM.txt#L6251)

### `number.timestamp`

`number.timestamp(pattern?: TEXT, language?: TEXT, format?: TimestampFormat) → TEXT`

Форматирует время из миллисекунд Unix в текст. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `pattern` — Вход.

- `language` — Вход.

- `format` — Передайте по имени. `TimestampFormat.DATE_TIME` — По умолчанию. `TimestampFormat.DATE` `TimestampFormat.TIME` `TimestampFormat.DAY_TIME` `TimestampFormat.CUSTOM`

[`VARIABLE_SET_TIMESTAMP_FROM_UNIX_TIME`](../../resources/LLM.txt#L6416)

### `number.toChar`

`number.toChar() → TEXT`

Создаёт символ по его числовому коду. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

[`VARIABLE_GET_CHAR_OF_NUMBER`](../../resources/LLM.txt#L5997)

<a id="group-on"></a>

## on

### `on ENTITY_BLOCK_FINISHED_FALLING`

`on ENTITY_BLOCK_FINISHED_FALLING`

Падающий блок завершает падение. Начальная цель — сущность. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`ENTITY_BLOCK_FINISHED_FALLING`](../../resources/LLM.txt#L1980)

### `on ENTITY_BLOCK_FORM`

`on ENTITY_BLOCK_FORM`

В результате действия сущности формируется блок. Начальная цель — сущность, создающая блок. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`ENTITY_BLOCK_FORM`](../../resources/LLM.txt#L1964)

### `on ENTITY_BLOCK_STARTED_FALLING`

`on ENTITY_BLOCK_STARTED_FALLING`

Блок начинает падать. Начальная цель — сущность. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`ENTITY_BLOCK_STARTED_FALLING`](../../resources/LLM.txt#L1972)

### `on ENTITY_BREAK_DOOR`

`on ENTITY_BREAK_DOOR`

Сущность ломает дверь. Начальная цель — сущность, например зомби. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`ENTITY_BREAK_DOOR`](../../resources/LLM.txt#L1986)

### `on ENTITY_CHANGE_BLOCK`

`on ENTITY_CHANGE_BLOCK`

Сущность меняет блок. Начальная цель — сущность, меняющая блок. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`ENTITY_CHANGE_BLOCK`](../../resources/LLM.txt#L1958)

### `on ENTITY_CREEPER_EXTINGUISH`

`on ENTITY_CREEPER_EXTINGUISH`

Подрыв крипера останавливается. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_CREEPER_EXTINGUISH`](../../resources/CP28.txt#L221)

### `on ENTITY_CREEPER_IGNITE`

`on ENTITY_CREEPER_IGNITE`

Крипера поджигают. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_CREEPER_IGNITE`](../../resources/CP28.txt#L226)

### `on ENTITY_CREEPER_POWER_EVENT`

`on ENTITY_CREEPER_POWER_EVENT`

Меняется состояние заряда крипера. Начальная цель — крипер. Событие можно отменить до ожидания.

[`ENTITY_CREEPER_POWER_EVENT`](../../resources/LLM.txt#L1873)

### `on ENTITY_DAMAGE_ANOTHER_ENTITY`

`on ENTITY_DAMAGE_ANOTHER_ENTITY`

Сущность наносит урон другой сущности. Начальная цель — получившая урон сущность, в том числе игрок. Роли — `Actor.damager`, `Actor.shooter`, `Actor.projectile`, `Actor.victim`. Данные — `Event.damage`, `Event.finalDamage`, `Event.damageReason`. Событие можно отменить до ожидания.

[`ENTITY_DAMAGE_ANOTHER_ENTITY`](../../resources/LLM.txt#L1747)

### `on ENTITY_DAMAGE_PLAYER`

`on ENTITY_DAMAGE_PLAYER`

Сущность наносит урон игроку. Начальная цель — пострадавший игрок. Роли — `Actor.damager`, `Actor.shooter`, `Actor.projectile`, `Actor.victim`. Данные — `Event.damage`, `Event.finalDamage`, `Event.damageReason`. Событие можно отменить до ожидания.

[`ENTITY_DAMAGE_PLAYER`](../../resources/LLM.txt#L1738)

### `on ENTITY_DEATH`

`on ENTITY_DEATH`

Сущность погибает. Начальная цель — погибшая сущность, кроме игрока. Роли — `Actor.damager`, `Actor.shooter`, `Actor.projectile`, `Actor.victim`. Данные — `Event.damage`, `Event.damageReason`, `Event.expAmount`.

[`ENTITY_DEATH`](../../resources/LLM.txt#L1756)

### `on ENTITY_DEATH_BY_ANOTHER_ENTITY`

`on ENTITY_DEATH_BY_ANOTHER_ENTITY`

Сущность погибает после урона от другой сущности. Начальная цель — погибшая сущность, в том числе игрок. Роли — `Actor.killer`, `Actor.victim`. Данные — `Event.damageReason`. Событие можно отменить до ожидания.

[`ENTITY_DEATH_BY_ANOTHER_ENTITY`](../../resources/LLM.txt#L1775)

### `on ENTITY_DEATH_BY_PROJECTILE`

`on ENTITY_DEATH_BY_PROJECTILE`

Сущность погибает от снаряда. Начальная цель — погибшая сущность, в том числе игрок. Роли — `Actor.killer`, `Actor.victim`. Данные — `Event.damageReason`. Событие можно отменить до ожидания.

[`ENTITY_DEATH_BY_PROJECTILE`](../../resources/LLM.txt#L1765)

### `on ENTITY_ENDER_MAN_ESCAPE`

`on ENTITY_ENDER_MAN_ESCAPE`

Эндермен пытается уйти. Начальная цель — эндермен. Данные — `Event.endermanEscapeReason`. Событие можно отменить до ожидания.

[`ENTITY_ENDER_MAN_ESCAPE`](../../resources/LLM.txt#L2069)

### `on ENTITY_ENDERMAN_ATTACK_PLAYER`

`on ENTITY_ENDERMAN_ATTACK_PLAYER`

Эндермен реагирует на взгляд игрока. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_ENDERMAN_ATTACK_PLAYER`](../../resources/CP28.txt#L231)

### `on ENTITY_ENTER_LOVE_MODE`

`on ENTITY_ENTER_LOVE_MODE`

Животное становится готово к размножению. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_ENTER_LOVE_MODE`](../../resources/CP28.txt#L236)

### `on ENTITY_ENTER_VEHICLE`

`on ENTITY_ENTER_VEHICLE`

Сущность садится в транспорт. Начальная цель — садящаяся в транспорт сущность, в том числе игрок. Роли — `Actor.victim`. Событие можно отменить до ожидания.

[`ENTITY_ENTER_VEHICLE`](../../resources/LLM.txt#L1883)

### `on ENTITY_EXIT_VEHICLE`

`on ENTITY_EXIT_VEHICLE`

Сущность покидает транспорт. Начальная цель — покидающая транспорт сущность, в том числе игрок. Роли — `Actor.victim`. Событие можно отменить до ожидания.

[`ENTITY_EXIT_VEHICLE`](../../resources/LLM.txt#L1891)

### `on ENTITY_EXPERIENCE_ORB_MERGE`

`on ENTITY_EXPERIENCE_ORB_MERGE`

Сферы опыта объединяются. Начальная цель — оставшаяся сфера, поглотившая другую. Событие можно отменить до ожидания.

[`ENTITY_EXPERIENCE_ORB_MERGE`](../../resources/LLM.txt#L2032)

### `on ENTITY_EXPLODE`

`on ENTITY_EXPLODE`

Сущность взрывается. Начальная цель — взрывающаяся сущность. Событие можно отменить до ожидания.

[`ENTITY_EXPLODE`](../../resources/LLM.txt#L1858)

### `on ENTITY_EXPLOSION_PRIME`

`on ENTITY_EXPLOSION_PRIME`

Начинается подготовка взрыва. Начальная цель — цель мира по умолчанию, а не взрывающаяся сущность. Событие можно отменить до ожидания.

[`ENTITY_EXPLOSION_PRIME`](../../resources/LLM.txt#L2092)

### `on ENTITY_FERTILIZE_EGG`

`on ENTITY_FERTILIZE_EGG`

Животное оплодотворяется. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_FERTILIZE_EGG`](../../resources/CP28.txt#L241)

### `on ENTITY_FIREWORK_EXPLODE`

`on ENTITY_FIREWORK_EXPLODE`

Взрывается фейерверк. Начальная цель — ракета фейерверка. Событие можно отменить до ожидания.

[`ENTITY_FIREWORK_EXPLODE`](../../resources/LLM.txt#L2087)

### `on ENTITY_HANGING_BREAK`

`on ENTITY_HANGING_BREAK`

Ломается навесная сущность, например рамка. Начальная цель — висящая сущность, например картина, рамка или узел поводка. Данные — `Event.hangingBreakReason`. Событие можно отменить до ожидания.

[`ENTITY_HANGING_BREAK`](../../resources/LLM.txt#L1994)

### `on ENTITY_INTERACT`

`on ENTITY_INTERACT`

Сущность взаимодействует с блоком. Начальная цель — нет цели. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`ENTITY_INTERACT`](../../resources/LLM.txt#L1952)

### `on ENTITY_INVENTORY_PICKUP_ITEM`

`on ENTITY_INVENTORY_PICKUP_ITEM`

Инвентарь подбирает лежащий предмет. Начальная цель — цель мира по умолчанию. Роли — `Actor.victim`. Данные — `Event.block`, `Event.blockLocation`, `Event.item`. Событие можно отменить до ожидания.

[`ENTITY_INVENTORY_PICKUP_ITEM`](../../resources/LLM.txt#L2008)

### `on ENTITY_ITEM_DESPAWN`

`on ENTITY_ITEM_DESPAWN`

Лежащий предмет исчезает. Начальная цель — цель мира по умолчанию, а не предмет. Данные — `Event.item`. Событие можно отменить до ожидания.

[`ENTITY_ITEM_DESPAWN`](../../resources/LLM.txt#L2024)

### `on ENTITY_ITEM_MERGE`

`on ENTITY_ITEM_MERGE`

Лежащие в мире стопки предметов объединяются. Начальная цель — один игрок мира. Без игроков возможна пустая выборка или последняя созданная сущность. Роли — `Actor.entity`, `Actor.victim`. Данные — `Event.item`. Событие можно отменить до ожидания.

[`ENTITY_ITEM_MERGE`](../../resources/LLM.txt#L2016)

### `on ENTITY_KILL_PLAYER`

`on ENTITY_KILL_PLAYER`

Сущность убивает игрока. Цель события по умолчанию — погибший игрок. Начальная цель — убитый игрок. Роли — `Actor.killer`, `Actor.victim`. Данные — `Event.damageReason`.

[`ENTITY_KILL_PLAYER`](../../resources/LLM.txt#L1785)

### `on ENTITY_KNOCKBACK_BY_ENTITY`

`on ENTITY_KNOCKBACK_BY_ENTITY`

Сущность отбрасывается другой сущностью. Начальная цель — отталкиваемая сущность, в том числе игрок. Роли — `Actor.damager`, `Actor.shooter`, `Actor.projectile`, `Actor.victim`. Данные — `Event.acceleration`, `Event.damage`, `Event.finalDamage`, `Event.damageReason`.

[`ENTITY_KNOCKBACK_BY_ENTITY`](../../resources/LLM.txt#L1793)

### `on ENTITY_LOAD_CROSSBOW`

`on ENTITY_LOAD_CROSSBOW`

Сущность заряжает арбалет. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_LOAD_CROSSBOW`](../../resources/CP28.txt#L246)

### `on ENTITY_PATH_FIND`

`on ENTITY_PATH_FIND`

Сущность выбирает маршрут движения. Начальная цель — моб. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`ENTITY_PATH_FIND`](../../resources/LLM.txt#L1817)

### `on ENTITY_PICKUP_ITEM`

`on ENTITY_PICKUP_ITEM`

Сущность подбирает предмет. Начальная цель — подбирающий моб, кроме игрока. Данные — `Event.item`. Событие можно отменить до ожидания.

[`ENTITY_PICKUP_ITEM`](../../resources/LLM.txt#L2002)

### `on ENTITY_POSE_CHANGE`

`on ENTITY_POSE_CHANGE`

Сущность меняет позу. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_POSE_CHANGE`](../../resources/CP28.txt#L251)

### `on ENTITY_POTION_EFFECT`

`on ENTITY_POTION_EFFECT`

У сущности изменяется эффект зелья. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_POTION_EFFECT`](../../resources/CP28.txt#L256)

### `on ENTITY_PROJECTILE_HIT_BLOCK`

`on ENTITY_PROJECTILE_HIT_BLOCK`

Снаряд попадает в блок. Начальная цель — цель мира по умолчанию, а не снаряд. Данные — `Event.block`, `Event.blockLocation`, `Event.blockFace`.

[`ENTITY_PROJECTILE_HIT_BLOCK`](../../resources/LLM.txt#L1929)

### `on ENTITY_PROJECTILE_HIT_ENTITY`

`on ENTITY_PROJECTILE_HIT_ENTITY`

Снаряд попадает в сущность. Начальная цель — снаряд. Роли — `Actor.damager`, `Actor.shooter`, `Actor.projectile`, `Actor.victim`. Данные — `Event.damage`, `Event.damageReason`.

[`ENTITY_PROJECTILE_HIT_ENTITY`](../../resources/LLM.txt#L1937)

### `on ENTITY_PROJECTILE_LAUNCH`

`on ENTITY_PROJECTILE_LAUNCH`

Сущность запускает снаряд. Начальная цель — снаряд. Роли — `Actor.shooter`, `Actor.projectile`. Событие можно отменить до ожидания.

[`ENTITY_PROJECTILE_LAUNCH`](../../resources/LLM.txt#L1921)

### `on ENTITY_REGAIN_HEALTH`

`on ENTITY_REGAIN_HEALTH`

Сущность восстанавливает здоровье. Начальная цель — исцелённая сущность, в том числе игрок. Данные — `Event.regainHealthAmount`, `Event.regainHealthReason`. Событие можно отменить до ожидания.

[`ENTITY_REGAIN_HEALTH`](../../resources/LLM.txt#L1850)

### `on ENTITY_REMOVE_FROM_WORLD`

`on ENTITY_REMOVE_FROM_WORLD`

Сущность удаляется из мира. Начальная цель — удалённая сущность.

[`ENTITY_REMOVE_FROM_WORLD`](../../resources/LLM.txt#L1810)

### `on ENTITY_RESURRECT`

`on ENTITY_RESURRECT`

Сущность воскрешается. Начальная цель — сущность на грани гибели, в том числе игрок. Роли — `Actor.killer`, `Actor.victim`. Данные — `Event.damageReason`. Событие можно отменить до ожидания.

[`ENTITY_RESURRECT`](../../resources/LLM.txt#L1841)

### `on ENTITY_SHEEP_DYE_WOOL`

`on ENTITY_SHEEP_DYE_WOOL`

Шерсть овцы меняет цвет. Начальная цель — овца. Событие можно отменить до ожидания.

[`ENTITY_SHEEP_DYE_WOOL`](../../resources/LLM.txt#L2080)

### `on ENTITY_SHEEP_REGROW_WOOL`

`on ENTITY_SHEEP_REGROW_WOOL`

У овцы отрастает шерсть. Начальная цель — овца. Событие можно отменить до ожидания.

[`ENTITY_SHEEP_REGROW_WOOL`](../../resources/LLM.txt#L2075)

### `on ENTITY_SHOOT_BOW`

`on ENTITY_SHOOT_BOW`

Сущность стреляет из лука. Начальная цель — стрелок, моб или игрок. Данные — `Event.item`. Событие можно отменить до ожидания.

[`ENTITY_SHOOT_BOW`](../../resources/LLM.txt#L1946)

### `on ENTITY_SHULKER_DUPLICATE`

`on ENTITY_SHULKER_DUPLICATE`

Шалкер создаёт копию. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_SHULKER_DUPLICATE`](../../resources/CP28.txt#L261)

### `on ENTITY_SLIME_SPLIT`

`on ENTITY_SLIME_SPLIT`

Слизень разделяется. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_SLIME_SPLIT`](../../resources/CP28.txt#L266)

### `on ENTITY_SPAWN`

`on ENTITY_SPAWN`

В мире появляется сущность. Начальная цель — появившаяся сущность. Данные — `Event.entitySpawnReason`. Событие можно отменить до ожидания.

[`ENTITY_SPAWN`](../../resources/LLM.txt#L1801)

### `on ENTITY_SPELL_CAST`

`on ENTITY_SPELL_CAST`

Сущность применяет заклинание. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_SPELL_CAST`](../../resources/CP28.txt#L271)

### `on ENTITY_START_GLIDING`

`on ENTITY_START_GLIDING`

Сущность начинает планировать. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_START_GLIDING`](../../resources/CP28.txt#L276)

### `on ENTITY_STOP_GLIDING`

`on ENTITY_STOP_GLIDING`

Сущность прекращает планировать. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_STOP_GLIDING`](../../resources/CP28.txt#L281)

### `on ENTITY_TAKE_DAMAGE`

`on ENTITY_TAKE_DAMAGE`

Сущность получает урон. Начальная цель — живое существо, получившее урон, кроме игрока. Роли — `Actor.damager`, `Actor.shooter`, `Actor.projectile`, `Actor.victim`. Данные — `Event.damage`, `Event.finalDamage`, `Event.damageReason`. Событие можно отменить до ожидания.

[`ENTITY_TAKE_DAMAGE`](../../resources/LLM.txt#L1729)

### `on ENTITY_TARGET`

`on ENTITY_TARGET`

Сущность меняет цель. Начальная цель — моб, выбирающий цель. Роли — `Actor.victim`. Данные — `Event.entityTargetReason`. Событие можно отменить до ожидания.

[`ENTITY_TARGET`](../../resources/LLM.txt#L1825)

### `on ENTITY_TELEPORT`

`on ENTITY_TELEPORT`

Сущность телепортируется. Начальная цель — телепортирующаяся сущность, кроме игрока. Данные — `Event.oldLocation`, `Event.newLocation`. Событие можно отменить до ожидания.

[`ENTITY_TELEPORT`](../../resources/LLM.txt#L1833)

### `on ENTITY_TRANSFORM`

`on ENTITY_TRANSFORM`

Сущность превращается. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_TRANSFORM`](../../resources/CP28.txt#L286)

### `on ENTITY_TURTLE_LAY_EGG`

`on ENTITY_TURTLE_LAY_EGG`

Черепаха откладывает яйца. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_TURTLE_LAY_EGG`](../../resources/CP28.txt#L291)

### `on ENTITY_UNLEASH`

`on ENTITY_UNLEASH`

С сущности снимается поводок. Начальная цель — сущность, отвязанная от поводка. Данные — `Event.unleashReason`.

[`ENTITY_UNLEASH`](../../resources/LLM.txt#L2063)

### `on ENTITY_VEHICLE_BLOCK_COLLISION`

`on ENTITY_VEHICLE_BLOCK_COLLISION`

Транспорт сталкивается с блоком. Начальная цель — транспорт. Данные — `Event.block`, `Event.blockLocation`.

[`ENTITY_VEHICLE_BLOCK_COLLISION`](../../resources/LLM.txt#L1899)

### `on ENTITY_VEHICLE_CREATE`

`on ENTITY_VEHICLE_CREATE`

В мире создаётся транспорт. Начальная цель — новый транспорт. Событие можно отменить до ожидания.

[`ENTITY_VEHICLE_CREATE`](../../resources/LLM.txt#L1878)

### `on ENTITY_VEHICLE_ENTITY_COLLISION`

`on ENTITY_VEHICLE_ENTITY_COLLISION`

Транспорт сталкивается с сущностью. Начальная цель — транспорт. Роли — `Actor.victim`. Событие можно отменить до ожидания.

[`ENTITY_VEHICLE_ENTITY_COLLISION`](../../resources/LLM.txt#L1905)

### `on ENTITY_VEHICLE_TAKE_DAMAGE`

`on ENTITY_VEHICLE_TAKE_DAMAGE`

Транспорт получает урон. Начальная цель — транспорт. Роли — `Actor.damager`, `Actor.shooter`, `Actor.projectile`, `Actor.victim`. Данные — `Event.damage`. Событие можно отменить до ожидания.

[`ENTITY_VEHICLE_TAKE_DAMAGE`](../../resources/LLM.txt#L1912)

### `on ENTITY_VILLAGER_ACQUIRE_TRADE`

`on ENTITY_VILLAGER_ACQUIRE_TRADE`

У жителя появляется новое торговое предложение. Начальная цель — житель или странствующий торговец. Событие можно отменить до ожидания.

[`ENTITY_VILLAGER_ACQUIRE_TRADE`](../../resources/LLM.txt#L2051)

### `on ENTITY_VILLAGER_CAREER_CHANGE`

`on ENTITY_VILLAGER_CAREER_CHANGE`

Житель меняет профессию. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_VILLAGER_CAREER_CHANGE`](../../resources/CP28.txt#L296)

### `on ENTITY_VILLAGER_REPLENISH_TRADE`

`on ENTITY_VILLAGER_REPLENISH_TRADE`

Житель пополняет торговое предложение. Начальная цель — житель.

[`ENTITY_VILLAGER_REPLENISH_TRADE`](../../resources/LLM.txt#L2056)

### `on ENTITY_VILLAGER_TRADE`

`on ENTITY_VILLAGER_TRADE`

Игрок торгуется с жителем. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_VILLAGER_TRADE`](../../resources/CP28.txt#L96)

### `on ENTITY_WARDEN_ANGER_CHANGE`

`on ENTITY_WARDEN_ANGER_CHANGE`

Варден меняет уровень злости. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`ENTITY_WARDEN_ANGER_CHANGE`](../../resources/CP28.txt#L301)

### `on ENTITY_WITCH_CONSUME_POTION`

`on ENTITY_WITCH_CONSUME_POTION`

Ведьма пьёт зелье. Начальная цель — ведьма. Данные — `Event.item`. Событие можно отменить до ожидания.

[`ENTITY_WITCH_CONSUME_POTION`](../../resources/LLM.txt#L2045)

### `on ENTITY_WITCH_THROW_POTION`

`on ENTITY_WITCH_THROW_POTION`

Ведьма бросает зелье. Начальная цель — ведьма. Данные — `Event.item`. Событие можно отменить до ожидания.

[`ENTITY_WITCH_THROW_POTION`](../../resources/LLM.txt#L2039)

### `on ENTITY_ZAP`

`on ENTITY_ZAP`

Молния превращает сущность. Начальная цель — новая сущность, которая заменит поражённую. Роли — `Actor.victim`. Событие можно отменить до ожидания.

[`ENTITY_ZAP`](../../resources/LLM.txt#L1865)

### `on PLAYER_AD`

`on PLAYER_AD`

Игрок посмотрел рекламу. Начальная цель — покупатель рекламы.

[`PLAYER_AD`](../../resources/LLM.txt#L1207)

### `on PLAYER_BLOCK_BREAK`

`on PLAYER_BLOCK_BREAK`

Игрок ломает блок. Начальная цель — игрок. Данные — `Event.block`, `Event.blockLocation`, `Event.blockFace`. Событие можно отменить до ожидания.

[`PLAYER_BLOCK_BREAK`](../../resources/LLM.txt#L1156)

### `on PLAYER_BLOCK_DAMAGE`

`on PLAYER_BLOCK_DAMAGE`

Игрок начал повреждать блок. Начальная цель — игрок. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`PLAYER_BLOCK_DAMAGE`](../../resources/LLM.txt#L1172)

### `on PLAYER_BLOCK_INTERACT`

`on PLAYER_BLOCK_INTERACT`

Игрок взаимодействует с блоком, воздухом или нажимной плитой. Начальная цель — игрок. Данные — `Event.item`, `Event.block`, `Event.blockLocation`, `Event.interactAction`, `Event.blockFace`. Событие можно отменить до ожидания.

[`PLAYER_BLOCK_INTERACT`](../../resources/LLM.txt#L1096)

### `on PLAYER_BLOCK_PLACE`

`on PLAYER_BLOCK_PLACE`

Игрок ставит блок. Начальная цель — игрок. Данные — `Event.block`, `Event.blockLocation`, `Event.blockFace`. Событие можно отменить до ожидания.

[`PLAYER_BLOCK_PLACE`](../../resources/LLM.txt#L1150)

### `on PLAYER_BREAK_ITEM`

`on PLAYER_BREAK_ITEM`

Предмет игрока сломался. Начальная цель — игрок. Данные — `Event.item`.

[`PLAYER_BREAK_ITEM`](../../resources/LLM.txt#L1352)

### `on PLAYER_BREED_ENTITIES`

`on PLAYER_BREED_ENTITIES`

Игрок вызвал размножение сущностей. Начальная цель — игрок, покормивший животных. Роли — `Actor.victim`. Данные — `Event.fatherUuid`, `Event.motherUuid`, `Event.item`, `Event.expAmount`. Событие можно отменить до ожидания.

[`PLAYER_BREED_ENTITIES`](../../resources/LLM.txt#L1531)

### `on PLAYER_BUY_POINTS`

`on PLAYER_BUY_POINTS`

Игрок купил очки. Начальная цель — покупатель очков. Данные — `Event.pointsPurchaseAmount`.

[`PLAYER_BUY_POINTS`](../../resources/LLM.txt#L1212)

### `on PLAYER_CHANGE_BEACON_EFFECT`

`on PLAYER_CHANGE_BEACON_EFFECT`

Игрок меняет эффекты маяка. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_CHANGE_BEACON_EFFECT`](../../resources/CP28.txt#L101)

### `on PLAYER_CHANGE_SLOT`

`on PLAYER_CHANGE_SLOT`

Игрок переключает активный слот панели. Начальная цель — игрок. Данные — `Event.newSlot`, `Event.oldSlot`. Событие можно отменить до ожидания.

[`PLAYER_CHANGE_SLOT`](../../resources/LLM.txt#L1321)

### `on PLAYER_CHANGE_VELOCITY`

`on PLAYER_CHANGE_VELOCITY`

Изменилась скорость игрока. Начальная цель — игрок. Данные — `Event.velocity`. Событие можно отменить до ожидания.

[`PLAYER_CHANGE_VELOCITY`](../../resources/LLM.txt#L1476)

### `on PLAYER_CHAT`

`on PLAYER_CHAT`

Игрок отправляет сообщение в чат плота. Для своей команды проверьте текст и вызовите Event.cancel() до ожидания. Начальная цель — автор сообщения. Данные — `Event.chatMessage`. Событие можно отменить до ожидания.

[`PLAYER_CHAT`](../../resources/LLM.txt#L1492)

### `on PLAYER_CLICK_INVENTORY`

`on PLAYER_CLICK_INVENTORY`

Игрок щёлкнул в инвентаре. Начальная цель — игрок. Данные — `Event.item`, `Event.clickedItem`, `Event.clickedSlot`, `Event.inventoryClickType`, `Event.cursorItem`, `Event.inventoryAction`, `Event.slotType`, `Event.clickedInventoryType`. Событие можно отменить до ожидания.

[`PLAYER_CLICK_INVENTORY`](../../resources/LLM.txt#L1285)

### `on PLAYER_CONSUME_ITEM`

`on PLAYER_CONSUME_ITEM`

Игрок употребляет предмет. Начальная цель — игрок. Данные — `Event.item`. Событие можно отменить до ожидания.

[`PLAYER_CONSUME_ITEM`](../../resources/LLM.txt#L1510)

### `on PLAYER_CRAFT_ITEM`

`on PLAYER_CRAFT_ITEM`

Игрок создаёт предмет по рецепту. Начальная цель — игрок. Данные — `Event.item`. Событие можно отменить до ожидания.

[`PLAYER_CRAFT_ITEM`](../../resources/LLM.txt#L1327)

### `on PLAYER_DAMAGE_ITEM`

`on PLAYER_DAMAGE_ITEM`

Предмет игрока теряет прочность. Начальная цель — игрок. Роли — `Actor.entity`. Данные — `Event.item`, `Event.itemDamage`. Событие можно отменить до ожидания.

[`PLAYER_DAMAGE_ITEM`](../../resources/LLM.txt#L1344)

### `on PLAYER_DAMAGE_MOB`

`on PLAYER_DAMAGE_MOB`

Игрок наносит урон мобу. Начальная цель — атакующий игрок. Роли — `Actor.entity`, `Actor.damager`, `Actor.victim`. Данные — `Event.damage`, `Event.finalDamage`, `Event.damageReason`. Событие можно отменить до ожидания.

[`PLAYER_DAMAGE_MOB`](../../resources/LLM.txt#L1437)

### `on PLAYER_DAMAGE_MOB_BY_PROJECTILE`

`on PLAYER_DAMAGE_MOB_BY_PROJECTILE`

Снаряд игрока наносит урон мобу. Начальная цель — стреляющий игрок. Роли — `Actor.entity`, `Actor.damager`, `Actor.shooter`, `Actor.projectile`, `Actor.victim`. Данные — `Event.damage`, `Event.finalDamage`, `Event.damageReason`. Событие можно отменить до ожидания.

[`PLAYER_DAMAGE_MOB_BY_PROJECTILE`](../../resources/LLM.txt#L1447)

### `on PLAYER_DAMAGE_PLAYER`

`on PLAYER_DAMAGE_PLAYER`

Игрок наносит урон другому игроку. Начальная цель — атакующий игрок. Роли — `Actor.damager`, `Actor.victim`. Данные — `Event.damage`, `Event.finalDamage`, `Event.damageReason`. Событие можно отменить до ожидания.

[`PLAYER_DAMAGE_PLAYER`](../../resources/LLM.txt#L1408)

### `on PLAYER_DEATH`

`on PLAYER_DEATH`

Игрок погиб. Начальная цель — погибший игрок. Данные — `Event.damageReason`.

[`PLAYER_DEATH`](../../resources/LLM.txt#L1398)

### `on PLAYER_DRAG_INVENTORY`

`on PLAYER_DRAG_INVENTORY`

Игрок распределяет предметы по слотам. Начальная цель — игрок. Данные — `Event.item`, `Event.inventoryDragType`. Событие можно отменить до ожидания.

[`PLAYER_DRAG_INVENTORY`](../../resources/LLM.txt#L1295)

### `on PLAYER_DROP_ITEM`

`on PLAYER_DROP_ITEM`

Игрок выбрасывает предмет. Начальная цель — игрок. Данные — `Event.item`. Событие можно отменить до ожидания.

[`PLAYER_DROP_ITEM`](../../resources/LLM.txt#L1309)

### `on PLAYER_EDIT_BOOK`

`on PLAYER_EDIT_BOOK`

Игрок редактирует книгу. Начальная цель — игрок. Роли — `Actor.entity`. Событие можно отменить до ожидания.

[`PLAYER_EDIT_BOOK`](../../resources/LLM.txt#L1366)

### `on PLAYER_ELYTRA_BOOST`

`on PLAYER_ELYTRA_BOOST`

Игрок ускоряется на элитрах. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_ELYTRA_BOOST`](../../resources/CP28.txt#L106)

### `on PLAYER_ENCHANT_ITEM`

`on PLAYER_ENCHANT_ITEM`

Игрок зачаровывает предмет. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_ENCHANT_ITEM`](../../resources/CP28.txt#L111)

### `on PLAYER_EXPERIENCE_CHANGE`

`on PLAYER_EXPERIENCE_CHANGE`

Изменилось количество опыта игрока. Начальная цель — игрок. Данные — `Event.expAmount`.

[`PLAYER_EXPERIENCE_CHANGE`](../../resources/LLM.txt#L1178)

### `on PLAYER_FISHING`

`on PLAYER_FISHING`

Изменилась стадия рыбалки игрока. Начальная цель — рыбачащий игрок. Роли — `Actor.victim`. Данные — `Event.fishingState`, `Event.fishingCaught`, `Event.item`. Событие можно отменить до ожидания.

[`PLAYER_FISHING`](../../resources/LLM.txt#L1164)

### `on PLAYER_FLOWER_POT_PLACE`

`on PLAYER_FLOWER_POT_PLACE`

Игрок кладёт растение в горшок. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_FLOWER_POT_PLACE`](../../resources/CP28.txt#L116)

### `on PLAYER_FLOWER_POT_REMOVE`

`on PLAYER_FLOWER_POT_REMOVE`

Игрок забирает растение из горшка. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_FLOWER_POT_REMOVE`](../../resources/CP28.txt#L121)

### `on PLAYER_FOOD_LEVEL_CHANGE`

`on PLAYER_FOOD_LEVEL_CHANGE`

Изменяется уровень голода игрока. Начальная цель — игрок. Данные — `Event.item`. Событие можно отменить до ожидания.

[`PLAYER_FOOD_LEVEL_CHANGE`](../../resources/LLM.txt#L1516)

### `on PLAYER_FURNACE_EXTRACT`

`on PLAYER_FURNACE_EXTRACT`

Игрок забирает результат из печи. Начальная цель — цель мира по умолчанию, а не забравший предметы игрок. Данные — `Event.block`, `Event.blockLocation`, `Event.item`.

[`PLAYER_FURNACE_EXTRACT`](../../resources/LLM.txt#L1335)

### `on PLAYER_GOLD_TRANSACTION`

`on PLAYER_GOLD_TRANSACTION`

Сработала транзакция с творческими монетами. Начальная цель — плательщик. Данные — `Event.creativeCoinTransactionAmount`, `Event.creativeCoinTransactionName`, `Event.creativeCoinTransactionDisplayName`.

[`PLAYER_GOLD_TRANSACTION`](../../resources/LLM.txt#L1198)

### `on PLAYER_HARVEST_BLOCK`

`on PLAYER_HARVEST_BLOCK`

Игрок собирает урожай с блока. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_HARVEST_BLOCK`](../../resources/CP28.txt#L126)

### `on PLAYER_HORSE_JUMP`

`on PLAYER_HORSE_JUMP`

Лошадь под управлением игрока прыгнула. Начальная цель — всадник. Роли — `Actor.entity`.

[`PLAYER_HORSE_JUMP`](../../resources/LLM.txt#L1261)

### `on PLAYER_INVENTORY_CLOSE`

`on PLAYER_INVENTORY_CLOSE`

Игрок закрыл инвентарь. Начальная цель — игрок. Данные — `Event.closeInventoryReason`.

[`PLAYER_INVENTORY_CLOSE`](../../resources/LLM.txt#L1277)

### `on PLAYER_INVENTORY_OPEN`

`on PLAYER_INVENTORY_OPEN`

Игрок открывает инвентарь. Начальная цель — игрок.

[`PLAYER_INVENTORY_OPEN`](../../resources/LLM.txt#L1269)

### `on PLAYER_ITEM_COOLDOWN`

`on PLAYER_ITEM_COOLDOWN`

Предмет игрока получает перезарядку. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_ITEM_COOLDOWN`](../../resources/CP28.txt#L131)

### `on PLAYER_ITEM_FRAME_CHANGE`

`on PLAYER_ITEM_FRAME_CHANGE`

Игрок изменяет содержимое рамки. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_ITEM_FRAME_CHANGE`](../../resources/CP28.txt#L136)

### `on PLAYER_ITEM_MEND`

`on PLAYER_ITEM_MEND`

Предмет игрока восстанавливает прочность опытом. Начальная цель — игрок. Роли — `Actor.entity`, `Actor.victim`. Данные — `Event.item`, `Event.expAmount`. Событие можно отменить до ожидания.

[`PLAYER_ITEM_MEND`](../../resources/LLM.txt#L1358)

### `on PLAYER_JOIN`

`on PLAYER_JOIN`

Игрок вошёл в режим игры на плоту. Событие повторяется и при /play. Сбрасывайте здесь только данные новой попытки. Начальная цель — вошедший игрок.

[`PLAYER_JOIN`](../../resources/LLM.txt#L1072)

### `on PLAYER_JUMP`

`on PLAYER_JUMP`

Игрок прыгнул. Можно сравнить позицию до прыжка и после первого шага. Начальная цель — игрок. Данные — `Event.oldLocation`, `Event.newLocation`. Событие можно отменить до ожидания.

[`PLAYER_JUMP`](../../resources/LLM.txt#L1238)

### `on PLAYER_KILL_MOB`

`on PLAYER_KILL_MOB`

Игрок убил моба. Начальная цель — игрок, совершивший убийство. Роли — `Actor.entity`, `Actor.killer`, `Actor.victim`. Данные — `Event.damageReason`.

[`PLAYER_KILL_MOB`](../../resources/LLM.txt#L1456)

### `on PLAYER_KILL_MOB_BY_PROJECTILE`

`on PLAYER_KILL_MOB_BY_PROJECTILE`

Снаряд игрока убил моба. Начальная цель — стреляющий игрок. Роли — `Actor.entity`, `Actor.killer`, `Actor.victim`. Данные — `Event.damageReason`.

[`PLAYER_KILL_MOB_BY_PROJECTILE`](../../resources/LLM.txt#L1466)

### `on PLAYER_KILL_PLAYER`

`on PLAYER_KILL_PLAYER`

Игрок погиб после урона от другого игрока. Начальная цель — игрок, совершивший убийство. Роли — `Actor.killer`, `Actor.victim`. Данные — `Event.damageReason`.

[`PLAYER_KILL_PLAYER`](../../resources/LLM.txt#L1428)

### `on PLAYER_LAUNCH_PROJECTILE`

`on PLAYER_LAUNCH_PROJECTILE`

Игрок запускает снаряд. Начальная цель — игрок, выпустивший снаряд. Роли — `Actor.projectile`. Событие можно отменить до ожидания.

[`PLAYER_LAUNCH_PROJECTILE`](../../resources/LLM.txt#L1502)

### `on PLAYER_LEASH_ENTITY`

`on PLAYER_LEASH_ENTITY`

Игрок привязал сущность поводком. Начальная цель — игрок. Роли — `Actor.entity`, `Actor.victim`. Данные — `Event.item`. Событие можно отменить до ожидания.

[`PLAYER_LEASH_ENTITY`](../../resources/LLM.txt#L1134)

### `on PLAYER_LECTERN_PAGE_CHANGE`

`on PLAYER_LECTERN_PAGE_CHANGE`

Игрок перелистывает книгу на кафедре. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_LECTERN_PAGE_CHANGE`](../../resources/CP28.txt#L141)

### `on PLAYER_LEFT_CLICK`

`on PLAYER_LEFT_CLICK`

Игрок нажал левую кнопку. Начальная цель — игрок. Данные — `Event.item`. Событие можно отменить до ожидания.

[`PLAYER_LEFT_CLICK`](../../resources/LLM.txt#L1116)

### `on PLAYER_LEVEL_CHANGE`

`on PLAYER_LEVEL_CHANGE`

Изменился уровень опыта игрока. Начальная цель — игрок. Данные — `Event.oldExperienceLevel`, `Event.newExperienceLevel`.

[`PLAYER_LEVEL_CHANGE`](../../resources/LLM.txt#L1184)

### `on PLAYER_LOOM_PATTERN_SELECT`

`on PLAYER_LOOM_PATTERN_SELECT`

Игрок выбирает узор на ткацком станке. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_LOOM_PATTERN_SELECT`](../../resources/CP28.txt#L146)

### `on PLAYER_MANIPULATE_ARMOR_STAND`

`on PLAYER_MANIPULATE_ARMOR_STAND`

Игрок взаимодействует со слотом стойки для брони. Начальная цель — игрок. Роли — `Actor.entity`, `Actor.victim`. Данные — `Event.item`, `Event.armorStandItem`, `Event.armorStandEquipmentSlot`. Событие можно отменить до ожидания.

[`PLAYER_MANIPULATE_ARMOR_STAND`](../../resources/LLM.txt#L1373)

### `on PLAYER_MAP_FILLED`

`on PLAYER_MAP_FILLED`

Игрок создаёт заполненную карту. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_MAP_FILLED`](../../resources/CP28.txt#L151)

### `on PLAYER_MOVE`

`on PLAYER_MOVE`

Игрок переместился. Начальная цель — игрок. Данные — `Event.oldLocation`, `Event.newLocation`. Событие можно отменить до ожидания.

[`PLAYER_MOVE`](../../resources/LLM.txt#L1244)

### `on PLAYER_NAME_ENTITY`

`on PLAYER_NAME_ENTITY`

Игрок называет сущность биркой. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_NAME_ENTITY`](../../resources/CP28.txt#L156)

### `on PLAYER_OPEN_SIGN`

`on PLAYER_OPEN_SIGN`

Игрок открывает редактор таблички. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_OPEN_SIGN`](../../resources/CP28.txt#L161)

### `on PLAYER_PICKUP_EXPERIENCE`

`on PLAYER_PICKUP_EXPERIENCE`

Игрок подбирает опыт. Начальная цель — игрок. Роли — `Actor.entity`, `Actor.victim`. Данные — `Event.expAmount`. Событие можно отменить до ожидания.

[`PLAYER_PICKUP_EXPERIENCE`](../../resources/LLM.txt#L1484)

### `on PLAYER_PICKUP_ITEM`

`on PLAYER_PICKUP_ITEM`

Игрок подбирает предмет. Начальная цель — игрок. Данные — `Event.item`. Событие можно отменить до ожидания.

[`PLAYER_PICKUP_ITEM`](../../resources/LLM.txt#L1303)

### `on PLAYER_PREPARE_ANVIL`

`on PLAYER_PREPARE_ANVIL`

Подготавливается результат обработки предмета на наковальне. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_PREPARE_ANVIL`](../../resources/CP28.txt#L166)

### `on PLAYER_PREPARE_ENCHANT`

`on PLAYER_PREPARE_ENCHANT`

Подготавливаются варианты зачарования предмета. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_PREPARE_ENCHANT`](../../resources/CP28.txt#L171)

### `on PLAYER_PREPARE_GRINDSTONE`

`on PLAYER_PREPARE_GRINDSTONE`

Подготавливается результат обработки предмета на точиле. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_PREPARE_GRINDSTONE`](../../resources/CP28.txt#L176)

### `on PLAYER_PROJECTILE_DAMAGE`

`on PLAYER_PROJECTILE_DAMAGE`

Снаряд игрока наносит урон другому игроку. Начальная цель — игрок, в которого попали. Роли — `Actor.entity`, `Actor.damager`, `Actor.shooter`, `Actor.projectile`, `Actor.victim`. Данные — `Event.damage`, `Event.finalDamage`, `Event.damageReason`. Событие можно отменить до ожидания.

[`PLAYER_PROJECTILE_DAMAGE`](../../resources/LLM.txt#L1418)

### `on PLAYER_QUIT`

`on PLAYER_QUIT`

Игрок покидает режим игры. После ожидания его цель может стать недоступной. Начальная цель — уходящий игрок.

[`PLAYER_QUIT`](../../resources/LLM.txt#L1081)

### `on PLAYER_REJOIN`

`on PLAYER_REJOIN`

Игрок уже в режиме игры и снова ввёл /play. Начальная цель — игрок, который ввёл /play.

[`PLAYER_REJOIN`](../../resources/LLM.txt#L1089)

### `on PLAYER_RESOURCE_PACK`

`on PLAYER_RESOURCE_PACK`

Клиент игрока сообщил новый статус набора ресурсов. Начальная цель — игрок. Данные — `Event.resourcePackStatus`.

[`PLAYER_RESOURCE_PACK`](../../resources/LLM.txt#L1525)

### `on PLAYER_RIGHT_CLICK`

`on PLAYER_RIGHT_CLICK`

Игрок нажал правую кнопку. Начальная цель — игрок. Данные — `Event.item`, `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`PLAYER_RIGHT_CLICK`](../../resources/LLM.txt#L1107)

### `on PLAYER_RIGHT_CLICK_ENTITY`

`on PLAYER_RIGHT_CLICK_ENTITY`

Игрок щёлкнул правой кнопкой по сущности. Начальная цель — игрок, который нажал. Роли — `Actor.entity`, `Actor.victim`. Событие можно отменить до ожидания.

[`PLAYER_RIGHT_CLICK_ENTITY`](../../resources/LLM.txt#L1125)

### `on PLAYER_RIPTIDE`

`on PLAYER_RIPTIDE`

Игрок совершает рывок трезубцем. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_RIPTIDE`](../../resources/CP28.txt#L181)

### `on PLAYER_SHEAR_BLOCK`

`on PLAYER_SHEAR_BLOCK`

Игрок использует ножницы на блоке. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_SHEAR_BLOCK`](../../resources/CP28.txt#L186)

### `on PLAYER_SMITH_ITEM`

`on PLAYER_SMITH_ITEM`

Игрок создаёт предмет на кузнечном столе. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_SMITH_ITEM`](../../resources/CP28.txt#L191)

### `on PLAYER_SNEAK`

`on PLAYER_SNEAK`

Игрок начал приседать. Начальная цель — игрок. Событие можно отменить до ожидания.

[`PLAYER_SNEAK`](../../resources/LLM.txt#L1218)

### `on PLAYER_SPRINT`

`on PLAYER_SPRINT`

Игрок начал бежать. Начальная цель — игрок. Событие можно отменить до ожидания.

[`PLAYER_SPRINT`](../../resources/LLM.txt#L1228)

### `on PLAYER_START_SPECTATING`

`on PLAYER_START_SPECTATING`

Игрок начинает наблюдение за сущностью. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_START_SPECTATING`](../../resources/CP28.txt#L196)

### `on PLAYER_STONECUTTER_SELECT`

`on PLAYER_STONECUTTER_SELECT`

Игрок выбирает предмет в камнерезе. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_STONECUTTER_SELECT`](../../resources/CP28.txt#L201)

### `on PLAYER_STOP_SPECTATING`

`on PLAYER_STOP_SPECTATING`

Игрок прекращает наблюдение за сущностью. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_STOP_SPECTATING`](../../resources/CP28.txt#L206)

### `on PLAYER_STOP_SPRINT`

`on PLAYER_STOP_SPRINT`

Игрок прекратил бег. Начальная цель — игрок. Событие можно отменить до ожидания.

[`PLAYER_STOP_SPRINT`](../../resources/LLM.txt#L1233)

### `on PLAYER_STOP_USING_ITEM`

`on PLAYER_STOP_USING_ITEM`

Игрок прекращает использование предмета. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_STOP_USING_ITEM`](../../resources/CP28.txt#L211)

### `on PLAYER_SWAP_HANDS`

`on PLAYER_SWAP_HANDS`

Игрок меняет предметы между руками. Начальная цель — игрок. Данные — `Event.item`. Событие можно отменить до ожидания.

[`PLAYER_SWAP_HANDS`](../../resources/LLM.txt#L1315)

### `on PLAYER_TAKE_DAMAGE`

`on PLAYER_TAKE_DAMAGE`

Игрок получает урон. Начальная цель — пострадавший игрок. Роли — `Actor.damager`, `Actor.shooter`, `Actor.projectile`, `Actor.victim`. Данные — `Event.damage`, `Event.finalDamage`, `Event.damageReason`. Событие можно отменить до ожидания.

[`PLAYER_TAKE_DAMAGE`](../../resources/LLM.txt#L1381)

### `on PLAYER_TAKE_FALL_DAMAGE`

`on PLAYER_TAKE_FALL_DAMAGE`

Игрок получает урон от падения. Начальная цель — пострадавший игрок. Данные — `Event.damage`, `Event.finalDamage`, `Event.damageReason`. Событие можно отменить до ожидания.

[`PLAYER_TAKE_FALL_DAMAGE`](../../resources/LLM.txt#L1392)

### `on PLAYER_TAKE_LECTERN_BOOK`

`on PLAYER_TAKE_LECTERN_BOOK`

Игрок забирает книгу с кафедры. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLAYER_TAKE_LECTERN_BOOK`](../../resources/CP28.txt#L216)

### `on PLAYER_TAME_ENTITY`

`on PLAYER_TAME_ENTITY`

Игрок приручил сущность. Начальная цель — игрок, приручивший существо. Роли — `Actor.entity`, `Actor.victim`. Данные — `Event.item`. Событие можно отменить до ожидания.

[`PLAYER_TAME_ENTITY`](../../resources/LLM.txt#L1142)

### `on PLAYER_TURNS_AROUND`

`on PLAYER_TURNS_AROUND`

Игрок повернул взгляд. Начальная цель — игрок. Событие можно отменить до ожидания.

[`PLAYER_TURNS_AROUND`](../../resources/LLM.txt#L1254)

### `on PLAYER_UNSNEAK`

`on PLAYER_UNSNEAK`

Игрок закончил приседать. Начальная цель — игрок. Событие можно отменить до ожидания.

[`PLAYER_UNSNEAK`](../../resources/LLM.txt#L1223)

### `on PLAYER_VOTE`

`on PLAYER_VOTE`

Игрок проголосовал за плот. Начальная цель — игрок, поставивший отметку «Нравится».

[`PLAYER_VOTE`](../../resources/LLM.txt#L1190)

### `on PLOT_BEACON_ACTIVATE`

`on PLOT_BEACON_ACTIVATE`

Маяк активируется. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_BEACON_ACTIVATE`](../../resources/CP28.txt#L306)

### `on PLOT_BEACON_DEACTIVATE`

`on PLOT_BEACON_DEACTIVATE`

Маяк деактивируется. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_BEACON_DEACTIVATE`](../../resources/CP28.txt#L311)

### `on PLOT_BELL_RING`

`on PLOT_BELL_RING`

Колокол звонит. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_BELL_RING`](../../resources/CP28.txt#L316)

### `on PLOT_BLOCK_BREW`

`on PLOT_BLOCK_BREW`

Варочная стойка завершает варку. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`, `Event.item`. Событие можно отменить до ожидания.

[`PLOT_BLOCK_BREW`](../../resources/LLM.txt#L1632)

### `on PLOT_BLOCK_BURN`

`on PLOT_BLOCK_BURN`

Горящий блок уничтожается огнём. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`PLOT_BLOCK_BURN`](../../resources/LLM.txt#L1574)

### `on PLOT_BLOCK_DISPENSE`

`on PLOT_BLOCK_DISPENSE`

Раздатчик или выбрасыватель выдаёт предмет. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`, `Event.item`, `Event.velocity`. Событие можно отменить до ожидания.

[`PLOT_BLOCK_DISPENSE`](../../resources/LLM.txt#L1677)

### `on PLOT_BLOCK_DISPENSE_LOOT`

`on PLOT_BLOCK_DISPENSE_LOOT`

Блок выдаёт награду. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_BLOCK_DISPENSE_LOOT`](../../resources/CP28.txt#L321)

### `on PLOT_BLOCK_EXP`

`on PLOT_BLOCK_EXP`

Блок создаёт опыт. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`, `Event.expAmount`.

[`PLOT_BLOCK_EXP`](../../resources/LLM.txt#L1701)

### `on PLOT_BLOCK_EXPLODE`

`on PLOT_BLOCK_EXPLODE`

Блок взрывается. Начальная цель — цель мира по умолчанию. Событие можно отменить до ожидания.

[`PLOT_BLOCK_EXPLODE`](../../resources/LLM.txt#L1598)

### `on PLOT_BLOCK_FADE`

`on PLOT_BLOCK_FADE`

Блок исчезает или меняется естественным образом. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`PLOT_BLOCK_FADE`](../../resources/LLM.txt#L1580)

### `on PLOT_BLOCK_FAILED_DISPENSE`

`on PLOT_BLOCK_FAILED_DISPENSE`

Раздатчик не смог выдать предмет. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_BLOCK_FAILED_DISPENSE`](../../resources/CP28.txt#L326)

### `on PLOT_BLOCK_FERTILIZE`

`on PLOT_BLOCK_FERTILIZE`

Блок удобряется костной мукой. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_BLOCK_FERTILIZE`](../../resources/CP28.txt#L331)

### `on PLOT_BLOCK_FORM`

`on PLOT_BLOCK_FORM`

В мире формируется блок. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`PLOT_BLOCK_FORM`](../../resources/LLM.txt#L1644)

### `on PLOT_BLOCK_FROM_TO`

`on PLOT_BLOCK_FROM_TO`

Блок перемещается или жидкость перетекает в другую клетку. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`PLOT_BLOCK_FROM_TO`](../../resources/LLM.txt#L1624)

### `on PLOT_BLOCK_GROW`

`on PLOT_BLOCK_GROW`

Блок растёт или переходит к следующей стадии роста. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`PLOT_BLOCK_GROW`](../../resources/LLM.txt#L1618)

### `on PLOT_BLOCK_IGNITE`

`on PLOT_BLOCK_IGNITE`

Блок на плоту загорается. Начальная цель — сущность, вызвавшая возгорание. Если огонь вызван блоком, выборка пуста. Данные — `Event.block`, `Event.blockLocation`, `Event.igniteReason`. Событие можно отменить до ожидания.

[`PLOT_BLOCK_IGNITE`](../../resources/LLM.txt#L1565)

### `on PLOT_BLOCK_PHYSICS`

`on PLOT_BLOCK_PHYSICS`

Для блока обновляется физика. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`PLOT_BLOCK_PHYSICS`](../../resources/LLM.txt#L1656)

### `on PLOT_BLOCK_SPREAD`

`on PLOT_BLOCK_SPREAD`

Блок распространяется на другую позицию. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`PLOT_BLOCK_SPREAD`](../../resources/LLM.txt#L1650)

### `on PLOT_BREWING_STAND_FUEL`

`on PLOT_BREWING_STAND_FUEL`

Варочная стойка расходует топливо. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`, `Event.item`, `Event.brewingStandFuelPower`.

[`PLOT_BREWING_STAND_FUEL`](../../resources/LLM.txt#L1638)

### `on PLOT_BREWING_START`

`on PLOT_BREWING_START`

Зельеварка начинает варение. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_BREWING_START`](../../resources/CP28.txt#L336)

### `on PLOT_CAMPFIRE_COOK`

`on PLOT_CAMPFIRE_COOK`

Костёр завершает приготовление. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_CAMPFIRE_COOK`](../../resources/CP28.txt#L341)

### `on PLOT_CAMPFIRE_START_COOK`

`on PLOT_CAMPFIRE_START_COOK`

Костёр начинает приготовление. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_CAMPFIRE_START_COOK`](../../resources/CP28.txt#L346)

### `on PLOT_CAULDRON_LEVEL_CHANGE`

`on PLOT_CAULDRON_LEVEL_CHANGE`

Меняется уровень жидкости в котле. Начальная цель — сущность, изменившая котёл. При дожде или капельнике выборка может быть пустой. Данные — `Event.block`, `Event.blockLocation`, `Event.cauldronWaterLevelChangeReason`, `Event.cauldronWaterLevelChangeOldLevel`, `Event.cauldronWaterLevelChangeNewLevel`. Событие можно отменить до ожидания.

[`PLOT_CAULDRON_LEVEL_CHANGE`](../../resources/LLM.txt#L1685)

### `on PLOT_COMPOST_ITEM`

`on PLOT_COMPOST_ITEM`

Воронка заполняет компостер. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_COMPOST_ITEM`](../../resources/CP28.txt#L351)

### `on PLOT_CRAFTER_CRAFT`

`on PLOT_CRAFTER_CRAFT`

Сборщик создаёт предмет. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_CRAFTER_CRAFT`](../../resources/CP28.txt#L356)

### `on PLOT_DATA_TRANSFER`

`on PLOT_DATA_TRANSFER(channel: TEXT)`

Плот получил данные по каналу, указанному в заголовке обработчика. Начальная цель — цель мира по умолчанию.

[`PLOT_DATA_TRANSFER`](../../resources/LLM.txt#L1555)

### `on PLOT_DISPENSE_ARMOR`

`on PLOT_DISPENSE_ARMOR`

Раздатчик надевает снаряжение на сущность. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_DISPENSE_ARMOR`](../../resources/CP28.txt#L361)

### `on PLOT_FURNACE_BURN`

`on PLOT_FURNACE_BURN`

Печь расходует предмет топлива. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`, `Event.item`, `Event.furnaceBurnTime`.

[`PLOT_FURNACE_BURN`](../../resources/LLM.txt#L1723)

### `on PLOT_FURNACE_SMELT`

`on PLOT_FURNACE_SMELT`

Печь заканчивает переплавку предмета. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`, `Event.item`, `Event.furnaceSourceItem`, `Event.furnaceResultItem`. Событие можно отменить до ожидания.

[`PLOT_FURNACE_SMELT`](../../resources/LLM.txt#L1715)

### `on PLOT_FURNACE_START_SMELT`

`on PLOT_FURNACE_START_SMELT`

Печь начинает переплавку. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_FURNACE_START_SMELT`](../../resources/CP28.txt#L366)

### `on PLOT_INVENTORY_MOVE_ITEM`

`on PLOT_INVENTORY_MOVE_ITEM`

Предмет перемещается между инвентарями. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`, `Event.item`.

[`PLOT_INVENTORY_MOVE_ITEM`](../../resources/LLM.txt#L1707)

### `on PLOT_LEAVES_DECAY`

`on PLOT_LEAVES_DECAY`

Листва опадает. Начальная цель — цель мира по умолчанию. Событие можно отменить до ожидания.

[`PLOT_LEAVES_DECAY`](../../resources/LLM.txt#L1605)

### `on PLOT_LOOT_GENERATE`

`on PLOT_LOOT_GENERATE`

В контейнере создаются предметы по таблице добычи. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_LOOT_GENERATE`](../../resources/CP28.txt#L371)

### `on PLOT_MOISTURE_CHANGE`

`on PLOT_MOISTURE_CHANGE`

Изменяется влажность грядки. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_MOISTURE_CHANGE`](../../resources/CP28.txt#L376)

### `on PLOT_NOTE_PLAY`

`on PLOT_NOTE_PLAY`

Нотный блок воспроизводит ноту. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`PLOT_NOTE_PLAY`](../../resources/LLM.txt#L1671)

### `on PLOT_PISTON_EXTEND`

`on PLOT_PISTON_EXTEND`

Поршень выдвигается. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`, `Event.blockFace`. Событие можно отменить до ожидания.

[`PLOT_PISTON_EXTEND`](../../resources/LLM.txt#L1586)

### `on PLOT_PISTON_RETRACT`

`on PLOT_PISTON_RETRACT`

Поршень втягивается. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`, `Event.blockFace`. Событие можно отменить до ожидания.

[`PLOT_PISTON_RETRACT`](../../resources/LLM.txt#L1592)

### `on PLOT_PORTAL_CREATE`

`on PLOT_PORTAL_CREATE`

В мире создаётся портал. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`PLOT_PORTAL_CREATE`](../../resources/LLM.txt#L1665)

### `on PLOT_REDSTONE_CHANGE`

`on PLOT_REDSTONE_CHANGE`

Изменяется сила сигнала редстоуна. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_REDSTONE_CHANGE`](../../resources/CP28.txt#L381)

### `on PLOT_SCULK_BLOOM`

`on PLOT_SCULK_BLOOM`

Катализатор распространяет скалк. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_SCULK_BLOOM`](../../resources/CP28.txt#L386)

### `on PLOT_SCULK_RECEIVE_VIBRATION`

`on PLOT_SCULK_RECEIVE_VIBRATION`

Скалк получает вибрацию. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_SCULK_RECEIVE_VIBRATION`](../../resources/CP28.txt#L391)

### `on PLOT_SHEAR_ENTITY`

`on PLOT_SHEAR_ENTITY`

Раздатчик стрижёт сущность. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_SHEAR_ENTITY`](../../resources/CP28.txt#L396)

### `on PLOT_SIGN_CHANGE`

`on PLOT_SIGN_CHANGE`

Меняется текст таблички. Начальная цель — цель мира по умолчанию, а не редактор таблички. Данные — `Event.block`, `Event.blockLocation`. Событие можно отменить до ожидания.

[`PLOT_SIGN_CHANGE`](../../resources/LLM.txt#L1693)

### `on PLOT_SPONGE_ABSORB`

`on PLOT_SPONGE_ABSORB`

Губка впитывает воду. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_SPONGE_ABSORB`](../../resources/CP28.txt#L401)

### `on PLOT_STRUCTURE_GROW`

`on PLOT_STRUCTURE_GROW`

В мире растёт дерево или другая структура. Начальная цель — цель мира по умолчанию. Данные — `Event.block`, `Event.blockLocation`, `Event.treeType`. Событие можно отменить до ожидания.

[`PLOT_STRUCTURE_GROW`](../../resources/LLM.txt#L1612)

### `on PLOT_TARGET_HIT`

`on PLOT_TARGET_HIT`

Снаряд попадает в мишень. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_TARGET_HIT`](../../resources/CP28.txt#L406)

### `on PLOT_TNT_PRIME`

`on PLOT_TNT_PRIME`

Динамит активируется. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_TNT_PRIME`](../../resources/CP28.txt#L411)

### `on PLOT_VAULT_DISPLAY_ITEM`

`on PLOT_VAULT_DISPLAY_ITEM`

Хранилище меняет показываемый предмет. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_VAULT_DISPLAY_ITEM`](../../resources/CP28.txt#L416)

### `on PLOT_VAULT_STATE_CHANGE`

`on PLOT_VAULT_STATE_CHANGE`

Хранилище меняет состояние. Начальная цель, отменяемость и доступные значения ещё не подтверждены.

[`PLOT_VAULT_STATE_CHANGE`](../../resources/CP28.txt#L421)

### `on PLOT_WORLD_STARTS`

`on PLOT_WORLD_STARTS`

Плот переключён в режим игры. При входе в пустой мир это событие не запускается. Начальная цель — цель мира по умолчанию.

[`PLOT_WORLD_STARTS`](../../resources/LLM.txt#L1539)

### `on PLOT_WORLD_STOPS`

`on PLOT_WORLD_STOPS`

Плот выходит из режима игры. Ожидания сбрасываются. Начальная цель — цель мира по умолчанию.

[`PLOT_WORLD_STOPS`](../../resources/LLM.txt#L1547)

<a id="group-particle"></a>

## particle

### `particle.equals`

`particle.equals(objects?: ANY ×27)`

Проверяет совпадение значения с одним из вариантов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_EQUALS`](../../resources/LLM.txt#L7308)

### `particle.exists`

`particle.exists()`

Проверяет существование переменной по адресу. Проверяется первая цель. При пустой выборке условие даёт `true`.

[`IF_VARIABLE_EXIST`](../../resources/LLM.txt#L7389)

### `particle.isType`

`particle.isType(state?: MARKER)`

Проверяет тип текущего значения. Коллекции и вид сущности этим условием не проверяются. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `state` — `TEXT` — По умолчанию. `NUMBER` `LOCATION` `VECTOR` `POTION` `PARTICLE` `ITEM` `TEXT_COMPONENT`

[`IF_VARIABLE_TYPE_EQUALS`](../../resources/LLM.txt#L7544)

### `particle.notEquals`

`particle.notEquals(objects?: ANY ×27)`

Проверяет отсутствие совпадений. У целых игровых значений сравнение отличается от оператора `!=`. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_NOT_EQUALS`](../../resources/LLM.txt#L7320)

<a id="group-potion"></a>

## potion

### `potion.equals`

`potion.equals(objects?: ANY ×27)`

Проверяет совпадение значения с одним из вариантов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_EQUALS`](../../resources/LLM.txt#L7308)

### `potion.exists`

`potion.exists()`

Проверяет существование переменной по адресу. Проверяется первая цель. При пустой выборке условие даёт `true`.

[`IF_VARIABLE_EXIST`](../../resources/LLM.txt#L7389)

### `potion.isType`

`potion.isType(state?: MARKER)`

Проверяет тип текущего значения. Коллекции и вид сущности этим условием не проверяются. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `state` — `TEXT` — По умолчанию. `NUMBER` `LOCATION` `VECTOR` `POTION` `PARTICLE` `ITEM` `TEXT_COMPONENT`

[`IF_VARIABLE_TYPE_EQUALS`](../../resources/LLM.txt#L7544)

### `potion.notEquals`

`potion.notEquals(objects?: ANY ×27)`

Проверяет отсутствие совпадений. У целых игровых значений сравнение отличается от оператора `!=`. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_NOT_EQUALS`](../../resources/LLM.txt#L7320)

<a id="group-set"></a>

## set

### `set.add`

`set.add(values?: ANY ×27)`

Добавляет элементы в множество. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `values` — Вход. До 27 значений.

[`SET_ADD`](../../resources/LLM.txt#L7208)

### `set.clear`

`set.clear(values?: ANY ×27)`

Очищает коллекцию по текущему адресу или заменяет её указанным содержимым. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `values` — Вход. До 27 значений.

[`SET_CREATE_OR_CLEAR`](../../resources/LLM.txt#L7197)

### `set.contains`

`set.contains(value?: ANY)`

Проверяет наличие элемента во множестве. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `value` — Вход.

[`IF_VARIABLE_SET_CONTAINS`](../../resources/LLM.txt#L7567)

### `set.copy`

`set.copy() → SET`

Записывает копию множества в выходной адрес. Выполняется для каждой подходящей цели. При некоторых входах запись пропускается.

[`SET_COPY`](../../resources/LLM.txt#L7234)

### `set.debugText`

`set.debugText() → TEXT`

Записывает текстовое представление множества. Выполняется для каждой подходящей цели.

[`SET_TO_STRING`](../../resources/LLM.txt#L7286)

### `set.difference`

`set.difference(otherSet?: SET)`

Удаляет из исходного множества элементы других множеств. Выполняется для каждой подходящей цели.

- `otherSet` — Вход.

[`SET_DIFFERENCE`](../../resources/LLM.txt#L7265)

### `set.equals`

`set.equals(objects?: ANY ×27)`

Проверяет совпадение значения с одним из вариантов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_EQUALS`](../../resources/LLM.txt#L7308)

### `set.exists`

`set.exists()`

Проверяет существование переменной по адресу. Проверяется первая цель. При пустой выборке условие даёт `true`.

[`IF_VARIABLE_EXIST`](../../resources/LLM.txt#L7389)

### `set.intersect`

`set.intersect(otherSet?: SET)`

Оставляет в исходном множестве общие элементы. Выполняется для каждой подходящей цели.

- `otherSet` — Вход.

[`SET_INTERSECT`](../../resources/LLM.txt#L7255)

### `set.isType`

`set.isType(state?: MARKER)`

Проверяет тип текущего значения. Коллекции и вид сущности этим условием не проверяются. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `state` — `TEXT` — По умолчанию. `NUMBER` `LOCATION` `VECTOR` `POTION` `PARTICLE` `ITEM` `TEXT_COMPONENT`

[`IF_VARIABLE_TYPE_EQUALS`](../../resources/LLM.txt#L7544)

### `set.notEquals`

`set.notEquals(objects?: ANY ×27)`

Проверяет отсутствие совпадений. У целых игровых значений сравнение отличается от оператора `!=`. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_NOT_EQUALS`](../../resources/LLM.txt#L7320)

### `set.remove`

`set.remove(values?: ANY ×27)`

Удаляет элементы из множества. Выполняется для каждой подходящей цели. Изменяет содержимое переданного адреса.

- `values` — Вход. До 27 значений.

[`SET_REMOVE`](../../resources/LLM.txt#L7218)

### `set.size`

`set.size() → NUMBER`

Записывает число элементов множества. Выполняется для каждой подходящей цели. При промахе записывает 0.

[`SET_SIZE`](../../resources/LLM.txt#L7226)

### `set.toList`

`set.toList() → LIST`

Записывает элементы множества в список в порядке добавления. Выполняется для каждой подходящей цели.

[`SET_TO_LIST`](../../resources/LLM.txt#L7275)

### `set.union`

`set.union(otherSet?: SET)`

Добавляет в исходное множество элементы других множеств. Выполняется для каждой подходящей цели.

- `otherSet` — Вход.

[`SET_UNION`](../../resources/LLM.txt#L7245)

<a id="group-text"></a>

## text

### `text.changeCase`

`text.changeCase(case?: TextCase) → TEXT`

Меняет регистр букв в выбранном режиме. Выполняется для каждой подходящей цели.

- `case` — Передайте по имени. `TextCase.UPPER` — Верхний регистр. По умолчанию. `TextCase.LOWER` — Нижний регистр. `TextCase.SWAP` — Обмен регистра.

[`VARIABLE_SET_TEXT_CASE`](../../resources/LLM.txt#L5975)

### `text.charAt`

`text.charAt(index?: NUMBER) → TEXT`

Читает символ на указанной позиции. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `index` — Вход. По умолчанию — 0.

[`VARIABLE_GET_SYMBOL_BY_INDEX`](../../resources/LLM.txt#L5896)

### `text.charCode`

`text.charCode() → NUMBER`

Читает числовой код символа. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

[`VARIABLE_GET_NUMBER_OF_CHAR`](../../resources/LLM.txt#L6007)

### `text.contains`

`text.contains(texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)`

Проверяет наличие подстроки. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `texts` — Вход. До 27 значений.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreColors` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_VARIABLE_TEXT_CONTAINS`](../../resources/LLM.txt#L7375)

### `text.endsWith`

`text.endsWith(texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)`

Проверяет, заканчивается ли текст одним из указанных суффиксов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `texts` — Вход. До 27 значений.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreColors` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_VARIABLE_TEXT_ENDS_WITH`](../../resources/LLM.txt#L7442)

### `text.equals`

`text.equals(objects?: ANY ×27)`

Проверяет совпадение значения с одним из вариантов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_EQUALS`](../../resources/LLM.txt#L7308)

### `text.exists`

`text.exists()`

Проверяет существование переменной по адресу. Проверяется первая цель. При пустой выборке условие даёт `true`.

[`IF_VARIABLE_EXIST`](../../resources/LLM.txt#L7389)

### `text.faceVector`

`text.faceVector() → VECTOR`

Создаёт вектор по направлению стороны блока. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

[`VARIABLE_CREATE_VECTOR_WITH_BLOCK_FACE`](../../resources/LLM.txt#L6593)

### `text.indexOf`

`text.indexOf(search: TEXT, from?: NUMBER, last?: boolean) → NUMBER`

Ищет позицию подстроки. Позиции считаются с 0. Выполняется для каждой подходящей цели.

- `search` — Вход.

- `from` — Вход. По умолчанию — 0.

- `last` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`VARIABLE_GET_INDEX_OF_SUBTEXT`](../../resources/LLM.txt#L5907)

### `text.isType`

`text.isType(state?: MARKER)`

Проверяет тип текущего значения. Коллекции и вид сущности этим условием не проверяются. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `state` — `TEXT` — По умолчанию. `NUMBER` `LOCATION` `VECTOR` `POTION` `PARTICLE` `ITEM` `TEXT_COMPONENT`

[`IF_VARIABLE_TYPE_EQUALS`](../../resources/LLM.txt#L7544)

### `text.length`

`text.length() → NUMBER`

Читает длину текста. Выполняется для каждой подходящей цели.

[`VARIABLE_GET_TEXT_LENGTH`](../../resources/LLM.txt#L5886)

### `text.matches`

`text.matches(regex?: TEXT, ignoreCase?: boolean, match?: Match, ignoreColors?: boolean)`

Сравнивает весь текст с регулярным выражением Java. Для поиска внутри строки можно обрамить образец `.*`. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `regex` — Вход.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `match` — Передайте по имени. `Match.ANY` — По умолчанию. `Match.ALL`

- `ignoreColors` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_VARIABLE_TEXT_EQUALS_REGEX`](../../resources/LLM.txt#L7456)

### `text.notEquals`

`text.notEquals(objects?: ANY ×27)`

Проверяет отсутствие совпадений. У целых игровых значений сравнение отличается от оператора `!=`. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_NOT_EQUALS`](../../resources/LLM.txt#L7320)

### `text.parseNumber`

`text.parseNumber() → NUMBER`

Читает число из всей строки, например `-3.5`. Пробелы, знак `+` и научная запись не принимаются. При ошибке прежний выход сохраняется. Выполняется для каждой подходящей цели.

[`VARIABLE_PARSE_NUMBER`](../../resources/LLM.txt#L5834)

### `text.regexGroup`

`text.regexGroup(regex: TEXT, group?: NUMBER) → TEXT`

Читает группу совпадения регулярного выражения. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `regex` — Вход.

- `group` — Вход. По умолчанию — 0.

[`VARIABLE_GET_GROUP_OF_REGEX`](../../resources/LLM.txt#L5961)

### `text.repeat`

`text.repeat(count?: NUMBER) → TEXT`

Повторяет текст заданное число раз. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `count` — Вход.

[`VARIABLE_REPEAT_TEXT`](../../resources/LLM.txt#L5846)

### `text.replace`

`text.replace(search?: TEXT, replacement?: TEXT, ignoreCase?: boolean, ignoreColors?: boolean) → TEXT`

Заменяет совпавший текст буквальным образцом. Выполняется для каждой подходящей цели.

- `search` — Вход.

- `replacement` — Вход.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreColors` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`VARIABLE_REPLACE_TEXT`](../../resources/LLM.txt#L5923)

### `text.replaceRegex`

`text.replaceRegex(regex: TEXT, replace: TEXT, firstOnly?: boolean, ignoreCase?: boolean, multiline?: boolean, literal?: boolean, unixLines?: boolean, comments?: boolean, dotAll?: boolean, canonicalEquivalence?: boolean) → TEXT`

Заменяет совпадения по регулярному выражению. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `regex` — Вход.

- `replace` — Вход.

- `firstOnly` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `multiline` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `literal` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `unixLines` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `comments` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `dotAll` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `canonicalEquivalence` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`VARIABLE_REPLACE_TEXT_BY_REGEX`](../../resources/LLM.txt#L5939)

### `text.slice`

`text.slice(start?: NUMBER, end?: NUMBER, mode?: TextRange) → TEXT`

Вырезает часть текста по начальной и конечной позициям. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `start` — Вход. По умолчанию — 0.

- `end` — Вход. По умолчанию — 1.

- `mode` — Передайте по имени. `TextRange.REMOVE` — По умолчанию. `TextRange.KEEP`

[`VARIABLE_CUT_TEXT`](../../resources/LLM.txt#L5857)

### `text.split`

`text.split(separator?: TEXT) → list<text>`

Разбивает текст буквальным разделителем. По умолчанию используется пробел. Пустые части в конце отбрасываются. Выполняется для каждой подходящей цели.

- `separator` — Вход. По умолчанию — пробел.

[`VARIABLE_SPLIT_TEXT`](../../resources/LLM.txt#L5874)

### `text.startsWith`

`text.startsWith(texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)`

Проверяет, начинается ли текст с одного из указанных префиксов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `texts` — Вход. До 27 значений.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreColors` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_VARIABLE_TEXT_STARTS_WITH`](../../resources/LLM.txt#L7428)

### `text.stripColors`

`text.stripColors() → TEXT`

Удаляет из текста коды цвета и оформления. Выполняется для каждой подходящей цели.

[`VARIABLE_CLEAR_COLORS_FROM_TEXT`](../../resources/LLM.txt#L5987)

### `text.textEquals`

`text.textEquals(texts?: TEXT ×27, ignoreCase?: boolean, ignoreColors?: boolean)`

Сравнивает текст с указанными вариантами. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `texts` — Вход. До 27 значений.

- `ignoreCase` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

- `ignoreColors` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`IF_VARIABLE_TEXT_EQUALS`](../../resources/LLM.txt#L7361)

### `text.toComponent`

`text.toComponent(separator?: Separator) → COMPONENT`

Соединяет компоненты текста. Выполняется для каждой подходящей цели.

- `separator` — Передайте по имени. `Separator.NONE` — Без разделителя. По умолчанию. `Separator.SPACE` — Пробел. `Separator.NEW_LINE` — Перевод строки.

[`VARIABLE_COMBINE_TEXT_COMPONENTS`](../../resources/LLM.txt#L6075)

<a id="group-unknown"></a>

## unknown

### `unknown.equals`

`unknown.equals(objects?: ANY ×27)`

Проверяет совпадение значения с одним из вариантов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_EQUALS`](../../resources/LLM.txt#L7308)

### `unknown.exists`

`unknown.exists()`

Проверяет существование переменной по адресу. Проверяется первая цель. При пустой выборке условие даёт `true`.

[`IF_VARIABLE_EXIST`](../../resources/LLM.txt#L7389)

### `unknown.isType`

`unknown.isType(state?: MARKER)`

Проверяет тип текущего значения. Коллекции и вид сущности этим условием не проверяются. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `state` — `TEXT` — По умолчанию. `NUMBER` `LOCATION` `VECTOR` `POTION` `PARTICLE` `ITEM` `TEXT_COMPONENT`

[`IF_VARIABLE_TYPE_EQUALS`](../../resources/LLM.txt#L7544)

### `unknown.notEquals`

`unknown.notEquals(objects?: ANY ×27)`

Проверяет отсутствие совпадений. У целых игровых значений сравнение отличается от оператора `!=`. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_NOT_EQUALS`](../../resources/LLM.txt#L7320)

<a id="group-vector"></a>

## vector

### `vector.add`

`vector.add(vectors: VECTOR ×27) → VECTOR`

Складывает векторы. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `vectors` — Вход. До 27 значений.

[`VARIABLE_SUM_OF_VECTORS`](../../resources/LLM.txt#L6655)

### `vector.align`

`vector.align(unitLength?: boolean) → VECTOR`

Направляет вектор вдоль одной координатной оси. Выполняется для каждой подходящей цели.

- `unitLength` — Передайте по имени. `false` — Выключить. По умолчанию. `true` — Включить.

[`VARIABLE_ALIGN_VECTOR`](../../resources/LLM.txt#L6728)

### `vector.angle`

`vector.angle(vector2: VECTOR, unit?: AngleUnit) → NUMBER`

Измеряет угол между векторами в градусах, от 0 до 180. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `vector2` — Вход.

- `unit` — Передайте по имени. `AngleUnit.DEGREES` — Градусы. По умолчанию. `AngleUnit.RADIANS` — Радианы.

[`VARIABLE_GET_ANGLE_BETWEEN_VECTORS`](../../resources/LLM.txt#L6751)

### `vector.blockFace`

`vector.blockFace() → TEXT`

Определяет сторону блока по направлению вектора. Выполняется для каждой подходящей цели.

[`VARIABLE_GET_BLOCK_FACE_OF_VECTOR`](../../resources/LLM.txt#L6806)

### `vector.coordinate`

`vector.coordinate(axis?: Axis) → NUMBER`

Читает компонент вектора по оси. Выполняется для каждой подходящей цели.

- `axis` — Передайте по имени. `Axis.X` — По умолчанию. `Axis.Y` `Axis.Z`

[`VARIABLE_GET_COORDINATE_OF_VECTOR`](../../resources/LLM.txt#L6603)

### `vector.cross`

`vector.cross(vector2: VECTOR) → VECTOR`

Вычисляет векторное произведение. Выполняется для каждой подходящей цели.

- `vector2` — Вход.

[`VARIABLE_CROSS_PRODUCT_OF_VECTORS`](../../resources/LLM.txt#L6706)

### `vector.divide`

`vector.divide(vector2: VECTOR) → VECTOR`

Делит один вектор на другой по компонентам. Выполняется для каждой подходящей цели.

- `vector2` — Вход.

[`VARIABLE_DIVIDE_VECTORS`](../../resources/LLM.txt#L6684)

### `vector.dot`

`vector.dot(vector2: VECTOR) → NUMBER`

Вычисляет скалярное произведение векторов. Выполняется для каждой подходящей цели.

- `vector2` — Вход.

[`VARIABLE_SCALAR_PRODUCT_OF_VECTORS`](../../resources/LLM.txt#L6695)

### `vector.equals`

`vector.equals(objects?: ANY ×27)`

Проверяет совпадение значения с одним из вариантов. Достаточно одной подходящей цели. При пустой выборке условие даёт `false`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_EQUALS`](../../resources/LLM.txt#L7308)

### `vector.exists`

`vector.exists()`

Проверяет существование переменной по адресу. Проверяется первая цель. При пустой выборке условие даёт `true`.

[`IF_VARIABLE_EXIST`](../../resources/LLM.txt#L7389)

### `vector.isType`

`vector.isType(state?: MARKER)`

Проверяет тип текущего значения. Коллекции и вид сущности этим условием не проверяются. Проверяется первая цель. При пустой выборке условие даёт `false`.

- `state` — `TEXT` — По умолчанию. `NUMBER` `LOCATION` `VECTOR` `POTION` `PARTICLE` `ITEM` `TEXT_COMPONENT`

[`IF_VARIABLE_TYPE_EQUALS`](../../resources/LLM.txt#L7544)

### `vector.length`

`vector.length() → NUMBER`

Вычисляет длину вектора. Выполняется для каждой подходящей цели.

[`VARIABLE_GET_LENGTH_OF_VECTOR`](../../resources/LLM.txt#L6636)

### `vector.midpoint`

`vector.midpoint(vector2: VECTOR) → VECTOR`

Вычисляет средний вектор между двумя векторами. Выполняется для каждой подходящей цели.

- `vector2` — Вход.

[`VARIABLE_GET_MID_POINT_BETWEEN_VECTORS`](../../resources/LLM.txt#L6742)

### `vector.multiply`

`vector.multiply(vector2: VECTOR) → VECTOR`

Перемножает соответствующие компоненты векторов. Выполняется для каждой подходящей цели.

- `vector2` — Вход.

[`VARIABLE_HADAMARD_PRODUCT_OF_VECTORS`](../../resources/LLM.txt#L6717)

### `vector.notEquals`

`vector.notEquals(objects?: ANY ×27)`

Проверяет отсутствие совпадений. У целых игровых значений сравнение отличается от оператора `!=`. Проверка должна пройти для всех целей. При пустой выборке условие даёт `true`.

- `objects` — Вход. До 27 значений.

[`IF_VARIABLE_NOT_EQUALS`](../../resources/LLM.txt#L7320)

### `vector.reflect`

`vector.reflect(vector2: VECTOR, scale?: NUMBER) → VECTOR`

Отражает вектор относительно нормали. Выполняется для каждой подходящей цели.

- `vector2` — Вход.

- `scale` — Вход. По умолчанию — 1.

[`VARIABLE_REFLECT_VECTOR`](../../resources/LLM.txt#L6764)

### `vector.rotateAround`

`vector.rotateAround(vector2: VECTOR, angle?: NUMBER, unit?: AngleUnit) → VECTOR`

Поворачивает вектор вокруг другого вектора. Выполняется для каждой подходящей цели.

- `vector2` — Вход.

- `angle` — Вход. По умолчанию — 1.

- `unit` — Передайте по имени. `AngleUnit.DEGREES` — Градусы. По умолчанию. `AngleUnit.RADIANS` — Радианы.

[`VARIABLE_ROTATE_VECTOR_AROUND_ANOTHER_VECTOR`](../../resources/LLM.txt#L6776)

### `vector.rotateOnAxis`

`vector.rotateOnAxis(angle?: NUMBER, axis?: Axis, unit?: AngleUnit) → VECTOR`

Поворачивает вектор вокруг координатной оси. Выполняется для каждой подходящей цели.

- `angle` — Вход. По умолчанию — 1.

- `axis` — Передайте по имени. `Axis.X` — По умолчанию. `Axis.Y` `Axis.Z`

- `unit` — Передайте по имени. `AngleUnit.DEGREES` — Градусы. По умолчанию. `AngleUnit.RADIANS` — Радианы.

[`VARIABLE_ROTATE_VECTOR_AROUND_AXIS`](../../resources/LLM.txt#L6791)

### `vector.scale`

`vector.scale(number?: NUMBER) → VECTOR`

Умножает компоненты вектора на число. Выполняется для каждой подходящей цели.

- `number` — Вход. По умолчанию — 1.

[`VARIABLE_MULTIPLY_VECTOR_BY_NUMBER`](../../resources/LLM.txt#L6673)

### `vector.subtract`

`vector.subtract(vectors: VECTOR ×27) → VECTOR`

Вычитает один вектор из другого. Выполняется для каждой подходящей цели. При неудаче прежний выход может сохраниться.

- `vectors` — Вход. До 27 значений.

[`VARIABLE_DIFFERENCE_OF_VECTORS`](../../resources/LLM.txt#L6664)

### `vector.unpack`

`vector.unpack() → { x?: NUMBER, y?: NUMBER, z?: NUMBER }`

Раскладывает вектор по указанным переменным X, Y и Z. Выполняется для каждой подходящей цели. Выберите результаты слева от `=` по имени через `{…}` или по позиции через `[…]`.

[`VARIABLE_GET_COORDINATES_OF_VECTOR`](../../resources/LLM.txt#L6613)

### `vector.withCoordinate`

`vector.withCoordinate(value?: NUMBER, axis?: Axis) → VECTOR`

Меняет один компонент вектора. Выполняется для каждой подходящей цели.

- `value` — Вход. По умолчанию — 1.

- `axis` — Передайте по имени. `Axis.X` — По умолчанию. `Axis.Y` `Axis.Z`

[`VARIABLE_SET_COORDINATE_OF_VECTOR`](../../resources/LLM.txt#L6625)

### `vector.withLength`

`vector.withLength(length?: NUMBER) → VECTOR`

Задаёт длину вектора, сохраняя направление. Выполняется для каждой подходящей цели.

- `length` — Вход. По умолчанию — 1.

[`VARIABLE_SET_LENGTH_OF_VECTOR`](../../resources/LLM.txt#L6644)

## Другие нативные блоки

Здесь собраны управляющие блоки и варианты работы с предметами из переменных. Для обычного кода см. [вызовы и таймеры](../time.md).

- [`PLAYER_GIVE_VAR_ITEMS`](../../resources/LLM.txt#L2862) — Выдаёт предметы из переменных. Предметы, которые не помещаются, теряются.

- [`PLAYER_SET_VAR_ITEMS`](../../resources/LLM.txt#L2884) — Заполняет инвентарь предметами из переменных.

- [`PLAYER_SET_VAR_ARMOR`](../../resources/LLM.txt#L2921) — Кладёт предметы из переменных в слоты брони.

- [`PLAYER_REMOVE_VAR_ITEMS`](../../resources/LLM.txt#L2961) — Удаляет из инвентаря предметы, прочитанные из переменных.

- [`PLAYER_SET_VAR_WITH_ITEM_COOLDOWN`](../../resources/LLM.txt#L3058) — Задаёт задержку использования типа предмета из переменной.

- [`PLAYER_GET_VAR_WITH_ITEM_COOLDOWN`](../../resources/LLM.txt#L3079) — Читает остаток задержки в тиках для типа предмета из переменной.

- [`GAME_WAIT`](../../resources/LLM.txt#L4492) — Откладывает остаток текущего списка действий. При пустой выборке продолжение отпадает.

- [`ELSE`](../../resources/LLM.txt#L4507) — Выполняет ветвь, если предыдущие условия цепочки ложны.

- [`ELSE_IF`](../../resources/LLM.txt#L4516) — Для следующего условия той же цепочки пишите `else if`.

- [`CALL_FUNCTION`](../../resources/LLM.txt#L4524) — Вызывает функцию с текущим событием и копией выборки.

- [`GAME_START_LOOP`](../../resources/LLM.txt#L4556) — Запускает таймер. Повторный запуск активного таймера не сбрасывает отсчёт.

- [`GAME_STOP_LOOP`](../../resources/LLM.txt#L4570) — Останавливает будущие проходы таймера. Ожидания сохраняются, следующий запуск продолжит остаток интервала.

- [`IF_PLAYER_HAS_VAR_WITH_ITEM`](../../resources/LLM.txt#L7949) — Сравнивает содержимое инвентаря с предметами из переменных.
