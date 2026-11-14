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

### World

## Compiling Data

**FIXME**
