# MZM to Tiled

## Tiled

## Extracting Data

**FIXME**

## Tiled Extension

**FIXME**

## Formats

**FIXME**

### Graphics

**FIXME** 8bpp BMP files, say which versions of the headers are supported.
**FIXME** Say the graphics must be 4bpp.

### MZM Palette

The previously describe format conosider a palette a Tiled tileset object with the *colors* property, which is a list of colors (as defined by Tiled).
You could create a Tiled tileset that matches this requirement and use it as a palette file.

Conveniently, the Tiled extension allows opening some common file formats as Tiled tilesets with a *colors* property that contains that palette's colors.
Currently the supported formats are:

- GIMP Palette version 1 (*.gpl)
- GIMP Palette version 2 (*.gpl)

**FIXME** Tell that each 4 BPP palette contains 16-colors, but that these palettes can contain any arbitrary number of colors and represent multiple consecutive palettes. This is done to help developing them, a palette will only need the right number of colkors when used, not when opened.

### MZM Tilemap

Tiled has the concept of tilemap, but this isn't what this section is about.

On the Game Boy Advance, [regular background tilemap](https://gbadev.net/tonc/regbg.html#sec-map) entries are 16 bit long values in the following format:

- The lower 10 bits are the tile's index in a 1024 tiles set.
- The 11th bit tells whether the tile is flipped horizontally.
- The 12th bit tells whether the tile is flipped vertically.
- The upper 4 bits are the palette's index in a 16 palettes set.

Contrary to regular background tilemaps, MZM tilemaps aren't organized in consecutive 32×32 blocks but are freely sized flattened 2D arrays of such entries, represented as unsigned numbers
They are used in some other formats described below.

### MZM Tileset (.mts)

**FIXME**

**FIXME** Clarify they don't match what a tileset is in Tiled, and they they are used as tilemaps too.

**FIXME** Tilesets currently use a custom undocumented format, make them use MZM's format like backgrounds.

### MZM Background (.mbg)

A MZM background represents the background layer drawn at the very back of a room, sometimes called BG3.
They are and are used for the background scenery of a room.

MZM background files are JSON files with the *.mbg* extension and containing an object with the following fields:

- *height*: the height of the background in tiles, must be 32 or 64.
- *width*: the width of the background in tiles, must be 32 or 64.
- *tiles*: a MZM tilemap of length *width*×*height*.
- *tileset*: the path to the *.mts* file providing the background tiles and palettes to render this background in Tiled.

The allowed width and height match those of a Game Boy Advance [regular background tilemap](https://gbadev.net/tonc/regbg.html#sec-map).

Note that the provided tileset is only there to help Tiled render the background outside of the context of a room.
When rendered in a room, the room's tileset will be used instead, leading to potentially different results.

**FIXME** This isn't true yet, make it true.

### MZM Room (.mrm)

**FIXME** Make the extension use the room's tileset to load the background.

**FIXME** Have a dedicated format and document it.

**FIXME** Max 16 hatches per room, cf. `MAX_AMOUNT_OF_HATCHES`. What is a hatch and how does it compare to a door? Should I rename doors into connections?

### Connections

Connections handle entering or leaving a room.
They have the following properties:
- a size in blocks
- a position in blocks
- a destination (a connection in another room)
- a connection type
- connection flags
- exit offsets

They also comes with expectations in:
- clipdata for the connection
- clipdata for the hatch, if any
- ground blocks for the connection, in some cases
- ground blocks for the hatch, if any

Most connections fall in a specific category that make them somewhat automatable.

Area connections are defined in `sAreaConnections`.

**FIXME** ConnectionAuto

| Kind                      | Size               | Connection      | Exit X | Exit Y | Clipdata | Ground                                   |
| ------------------------- | ------------------ | --------------- | ------ | ------ | -------- | ---------------------------------------- |
| DoorLeftward              | 1×4                | Closed hatch    | 32     | 0      | Door     | Blue hatch on its right                  |
| DoorRightward             | 1×4                | Closed hatch    | -32    | 0      | Door     | Blue hatch on its left                   |
| LockedDoorLeftward        | 1×4                | Closed hatch    | 32     | 0      | Door     | Gray hatch on its right                  |
| LockedDoorRightward       | 1×4                | Closed hatch    | -32    | 0      | Door     | Gray hatch on its left                   |
| MissileDoorLeftward       | 1×4                | Closed hatch    | 32     | 0      | Door     | Red hatch on its right                   |
| MissileDoorRightward      | 1×4                | Closed hatch    | -32    | 0      | Door     | Red hatch on its left                    |
| SuperMissileDoorLeftward  | 1×4                | Closed hatch    | 32     | 0      | Door     | Green hatch on its right                 |
| SuperMissileDoorRightward | 1×4                | Closed hatch    | -32    | 0      | Door     | Green hatch on its left                  |
| PowerBombDoorLeftward     | 1×4                | Closed hatch    | 32     | 0      | Door     | Yellow hatch on its right                |
| PowerBombDoorRightward    | 1×4                | Closed hatch    | -32    | 0      | Door     | Yellow hatch on its left                 |
| GateLeftward              | 1×?                | No hatch        | 16     | 0      | Door     | Covered by graphics, no cliff on exit    |
| GateRightward             | 1×?                | No hatch        | -16    | 0      | Door     | Covered by graphics, no cliff on exit    |
| PathLeftward              | 1×?                | No hatch        | 12     | 0      | Door     | Not covered by graphics or cliff on exit |
| PathRightward             | 1×?                | No hatch        | -12    | 0      | Door     | Not covered by graphics or cliff on exit |
| ElevatorUpward            | ?×1, typically 3×1 | Area transition | Center | 0      | Up       |                                          |
| ElevatorDownward          | ?×1, typically 3×1 | Area transition | Center | 0      | Down     |                                          |
| ShaftUpward               | ?×1                | No hatch        | 0      | 16     | Up       |                                          |
| ShaftDownward             | ?×1                | No hatch        | 0      | -16    | Down     |                                          |

**FIXME** ConnectionCustom

### World

## Compiling Data

**FIXME**
