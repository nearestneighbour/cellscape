## Config file syntax

* Lines starting with # are ignored.
* Lines are formatted as `KEY = VALUE`, spaces are removed (including within (string) values!).
* Config files (.conf) stored in config/ can be loaded by their name, otherwise specify the relative or absolute path.
* config/default.conf shows the default values, same as shown below.

## Default config file

```
# Window settings
WINW      = 800
WINH      = 800
GRID      = 40
FPS       = 30
TITLE     = CELLSCAPE
FONTNAME  = AlanSans-Bold.ttf

# Debug settings
SHOWFPS   = 0
SHOWNUM   = 0
SHOWALPHA = 0
PRINTCFG  = 0

# Cell settings
SEED      = 0
PROB      = 0.1
HUESHIFT  = 6
MAXDIFF   = 30
FADE      = 0.1
TAKEALL   = 1
CLICKADD  = 1

# Generate random food scatter
RANDFOOD  = 0
RANDSRC   = 0
GENFOOD   = 0.0

# Manually specify pre-existing cells
CELL      = 1, 0, 10, 10, 0, 255
CELL      = 0, 1, 13, 13, 0, 128
```

## Config settings definitions

### Window settings

Setting   | Type   | Default           | Description
----------|--------|-------------------|------------
WINW      | int    | 800               | Window width (px)
WINH      | int    | 800               | Window height (px)
GRID      | int    | 40                | Grid size (px)
FPS       | int    | 30                | Frames per second
TITLE     | string | CELLSCAPE         | Window title
FONTNAME  | string | AlanSans-Bold.ttf | Font filename for text

### Debug settings

Setting   | Type   | Default   | Description
----------|--------|-----------|------------
SHOWFPS   | 1/0    | 0         | Whether to show actual FPS
SHOWNUM   | 1/0    | 0         | Whether to show total number of cells
SHOWALPH  | 1/0    | 0         | Whether to show cell alpha upon mouse hover
PRINTCFG  | 1/0    | 0         | Whether to print settings upon program start

### Cell settings

Setting   | Type   | Default   | Description
----------|--------|-----------|------------
SEED      | int    | 0         | Random seed for std::rand(); 0 results in a randomized seed
PROB      | float  | 0.1       | Cell action probability; when PROB = 1.0, a Cell with alpha 255 has 100% chance to act
HUESHIFT  | int    | 6         | Shift in hue when a cell replicates
MAXDIFF   | int    | 30        | Max difference in hue in order for a cell to recognize another as one of their own
FADE      | float  | 0.1       | Decrease in alpha, per frame; when FADE = 1.0, Cell lifetime is 255 frames maximum
TAKEALL   | 1/0    | 1         | Choose mechanism used for capturing another cell
CLICKADD  | 1/0    | 1         | Whether you can add cells with mouse clicks; left-click will add a new source; right-click will add food

### Environment settings

Setting   | Type   | Default   | Description
----------|--------|-----------|------------
RANDFOOD  | int    | 0         | How many (uniformly distributed) random food cells to place
RANDSRC   | int    | 0         | How many (uniformly distributed) random sources to place
GENFOOD   | float  | 0.0       | How many new food cells to create, per frame

#### Placing cells in config

Syntax: `CELL = source, food, x, y, hue, alpha`

Term   | Type  | Description
-------|-------|------------
source | 0/1   | Whether Cell is a source (i.e. doesn't fade away)
food   | 0/1   | Whether Cell is food (i.e. is neutral and doesn't act)
x      | int   | Cell x position in grid
y      | int   | Cell y position in grid
hue    | int   | Cell hue indicates identity; value is mod 360
alpha  | 0-255 | Cell strength indicates how likely cell is to act and/or how long it will live

Default config regarding pre-existing cells:

```
CELL     = 1, 0, 10, 10, 0, 255
CELL     = 0, 1, 13, 13, 0, 128
```
