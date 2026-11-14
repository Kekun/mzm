const TILESET_WIDTH = 32;

const GRAPHICS_TILE_WIDTH = 8;
const GRAPHICS_TILE_HEIGHT = 8;

const PALETTES_COUNT = 16;
const PALETTE_LENGTH = 16;

const COMMON_TILESET_Y = 64 * 8;
const COMMON_TILESET_HEIGHT = 128 * 8;

const defaultCommonTilesetPalettesPath = FileInfo.joinPaths(tiled.projectFilePath, "..", "tilesets", "default_common.gpl");
const defaultDoorsTilesetPalettesPath = FileInfo.joinPaths(tiled.projectFilePath, "..", "tilesets", "default_doors.gpl");
const commonTilesetPath = FileInfo.joinPaths(tiled.projectFilePath, "..", "tilesets", "tileset_common.fg.bmp");

function mzmColor(color)
{
    if (color === tiled.color("invalid"))
        throw new TypeError("Invalid color: " + color);

    // FIXME Add support for named colors and 3 hex digit colors, maybe?
    let values = color.toString().match(/^#([\da-fA-F]{2})([\da-fA-F]{2})([\da-fA-F]{2})([\da-fA-F]{2})?$/);
    if (values[4])
        // ARGB
        return {
            red: parseInt(values[2], 16),
            green: parseInt(values[3], 16),
            blue: parseInt(values[4], 16),
            alpha: parseInt(values[1], 16),
        };
    else
        // RGB
        return {
            red: parseInt(values[1], 16),
            green: parseInt(values[2], 16),
            blue: parseInt(values[3], 16),
            alpha: 255,
        };
}

function mzmColorStringMakeOpaque(color)
{
    color = mzmColor(color);
    return tiled.color(color.red / 255, color.green / 255, color.blue / 255, 1).toString();
}

function mzmColorStringMakeTransparent(color)
{
    color = mzmColor(color);
    return tiled.color(color.red / 255, color.green / 255, color.blue / 255, 0).toString();
}

function mzmGimpPaletteRead(filename, internal = false)
{
    // https://developer.gimp.org/core/standards/gpl/

    let file = new BinaryFile(filename);
    let lines = file.readAll().toString().split(/\r?\n/);
    file.close();

    if (lines.length == 0)
        throw new TypeError("Not a GIMP Palette file: " + filename);
    if (lines[0] != "GIMP Palette")
        throw new TypeError("Not a GIMP Palette file: " + filename);

    let columns = 0;

    let bodyStart = 1;

    // GIMP Palette format version 2 header
    if (lines.length > 1 && lines[1].match(/^Name: (.*)/)) {
        bodyStart = 2;

        if (lines.length > 2 && lines[2].match(/^Columns: (.*)/)) {
            bodyStart = 3;
        }
    }

    let hexColorTable = new Array();
    for (let line = bodyStart; line < lines.length; line++) {
        // Skip comments
        if (lines[line].match(/^#(.*)/)) continue;

        // Skip empty lines
        if (lines[line].match(/^$/)) continue;

        let values = lines[line].match(/^\s*(\d+)\s+(\d+)\s+(\d+)\s*(.*)?\s*$/)
        if (values.length >= 4) {
            let red = parseInt(values[1], 10);
            let green = parseInt(values[2], 10);
            let blue = parseInt(values[3], 10);
            if (red < 0 || red > 255 || green < 0 || green > 255 || blue < 0 || blue > 255)
                throw new TypeError("Invalid color: " + lines[line]);

            // The first color of each 16 colors palette is transparent.
            if (internal && hexColorTable.length % 16 == 0)
                hexColorTable.push(tiled.color(red / 255, green / 255, blue / 255, 0));
            else
                hexColorTable.push(tiled.color(red / 255, green / 255, blue / 255));
        }
    }

    if (internal && hexColorTable.length % 16 != 0)
        throw new TypeError("Invalid colors count: " + filename);

    return hexColorTable;
}

function mzmCreateBmp(width, height) {
    return {
        width: width,
        height: height,
        colorTable: new Array(),
        pixels: new Uint8Array(width * height)
    };
}

function mzmReadBmp(filename) {
    let file = new BinaryFile(filename, BinaryFile.ReadOnly);
    let buffer = file.readAll();
    file.close();

    if (buffer.slice(0, 2).toString() != "BM")
        throw new TypeError("Not a BMP file: " + filename);

    if (new Uint32Array(buffer.slice(4, 8))[0] != 0)
        throw new TypeError("Not a BMP file: " + filename);

    let fileSize = new Uint16Array(buffer.slice(2, 4))[0];
    if (fileSize != buffer.byteLength)
        throw new TypeError("Invalid BMP file, invalid file size: " + filename);

    let pixelsOffset = new Uint32Array(buffer.slice(10, 14))[0];

    let headerSize = new Uint32Array(buffer.slice(14, 18))[0];
    if (headerSize != 40)
        throw new TypeError("Unsupported BMP file, needs BITMAPINFOHEADER: " + filename);

    let width = new Uint32Array(buffer.slice(18, 22))[0];
    let height = new Uint32Array(buffer.slice(22, 26))[0];

    let planes = new Uint16Array(buffer.slice(26, 28))[0];
    if (planes != 1)
        throw new TypeError("Invalid BMP file, invalid planes count: " + filename);

    let bpp = new Uint16Array(buffer.slice(28, 30))[0];
    if (bpp != 8)
        throw new TypeError("Unsupported BMP file, needs 8 bits per pixel: " + filename);

    let compression = new Uint32Array(buffer.slice(30, 34))[0];
    // FIXME Handle compression
    let imageSize = new Uint32Array(buffer.slice(34, 38))[0];
    // FIXME Handle imageSize

    let colorTableSize = new Uint32Array(buffer.slice(46, 50))[0];
    if (colorTableSize % 16 != 0)
        throw new TypeError("Unsupported BMP file, needs number palette size to be a multiple of 16: " + filename);

    let colorTableOffset = headerSize + 14;

    let hexColorTable = new Array();
    let colorTable = new Uint8Array(buffer.slice(colorTableOffset, colorTableOffset + colorTableSize * 4));
    for (var color = 0; color < colorTableSize; color++) {
        let red = colorTable[color * 4 + 2];
        let green = colorTable[color * 4 + 1];
        let blue = colorTable[color * 4 + 0];
        let hexColor = color == 0 ? tiled.color(red / 255, green / 255, blue / 255, 0) : tiled.color(red / 255, green / 255, blue / 255);
        hexColorTable.push(hexColor);
    }

    let pixels = new Uint8Array(buffer.slice(pixelsOffset, pixelsOffset + (width * height)));

    return {
        width: width,
        height: height,
        colorTable: hexColorTable,
        pixels: pixels
    };
}

function mzmGetColorTable(commonPalettes, doorsPalettes, tilesetPalettes) {
    if (commonPalettes.length < 16)
        throw new TypeError("Invalid palette length, expected at least 16: " + commonPalettes.length);
    if (doorsPalettes.length < 16)
        throw new TypeError("Invalid palette length, expected at least 16: " + doorsPalettes.length);
    if (tilesetPalettes.length < (14 * 16))
        throw new TypeError("Invalid palette length, expected at least 224: " + tilesetPalettes.length);

    let colorTable = new Array();
    colorTable = colorTable.concat(commonPalettes.slice(0, 16), doorsPalettes.slice(0, 16), tilesetPalettes.slice(0, 14 * 16));

    for (let i = 0; i < colorTable.length; i++)
        if (i % 16 == 0)
            colorTable[i] = mzmColorStringMakeTransparent(colorTable[i]);
        else
            colorTable[i] = mzmColorStringMakeOpaque(colorTable[i]);

    return colorTable;
}

function mzmTilesetFromBmps(bmps, commonPalettes, doorsPalettes, tilesetPalettes)
{
    for (let i; i < bmps.length; i++) {
        if (bmps[i].width != GRAPHICS_TILE_WIDTH)
            throw new TypeError("Invalid tileset width, needs " + GRAPHICS_TILE_WIDTH + ", got " + bmps[i].width);
        if (bmps[i].height % GRAPHICS_TILE_HEIGHT != 0)
            throw new TypeError("Invalid tileset height, needs multiple of " + GRAPHICS_TILE_HEIGHT + ", got " + bmps[i].height);
    }

    let tilesetWidth = GRAPHICS_TILE_WIDTH * PALETTES_COUNT;
    let tilesetHeight = COMMON_TILESET_Y + bmps.reduce(function(acc, bmp) {
        acc += bmp.height;
        return acc;
    }, 0);

    let image = new Image(tilesetWidth, tilesetHeight, Image.Format_Indexed8);

    let colorTable = mzmGetColorTable(commonPalettes, doorsPalettes, tilesetPalettes);
    image.setColorTable(colorTable);

    let compoundY = 0;
    for (let i = 0; i < bmps.length; i++) {
        // Drawn the graphics' tiles
        for (var y = 0; y < bmps[i].height; y++) {
            for (var x = 0; x < bmps[i].width; x++) {
                // BMP has images stored upside-down.
                let invertedY = bmps[i].height - 1 - y;
                let index = bmps[i].pixels[x + (invertedY * bmps[i].width)];
                for (var palette = 0; palette < PALETTES_COUNT; palette++) {
                    // Each palette is an 8 pixels column.
                    image.setPixel(x + 8 * palette, y + compoundY, index + palette * PALETTE_LENGTH);
                }
            }
        }
        compoundY += bmps[i].height;
    }

    let tileset = new Tileset("Tiles");
    tileset.setTileSize(8, 8);
    tileset.loadFromImage(image);

    return tileset;
}

function mzmTilesetRead(filename)
{
    let file = new BinaryFile(filename);
    let fileContent = JSON.parse(file.readAll().toString());
    file.close();

    let tilemap = new TileMap();
    tilemap.setSize(TILESET_WIDTH, fileContent["rows"] * 2);
    tilemap.setTileSize(8, 8);
    tilemap.orientation = TileMap.Orthogonal;

    let backgroundGraphicsRelPath = fileContent["backgroundGraphics"];
    let backgroundGraphicsPath = FileInfo.joinPaths(filename, "..", backgroundGraphicsRelPath);
    tilemap.setProperty("backgroundGraphics", backgroundGraphicsRelPath);

    let foregroundGraphicsRelPath = fileContent["foregroundGraphics"];
    let foregroundGraphicsPath = FileInfo.joinPaths(filename, "..", foregroundGraphicsRelPath);
    tilemap.setProperty("foregroundGraphics", foregroundGraphicsRelPath);

    let paletteRelPath = tiled.filePath(fileContent["palette"]);
    let palettePath = FileInfo.joinPaths(filename, "..", paletteRelPath);
    tilemap.setProperty("palette", palettePath);

    let palette = tiled.tilesetFormatForFile(palettePath).read(palettePath).property("colors");
    let defaultCommonTilesetPalettes = mzmGimpPaletteRead(defaultCommonTilesetPalettesPath, true);
    let defaultDoorsTilesetPalettes = mzmGimpPaletteRead(defaultDoorsTilesetPalettesPath, true);

    let commonTilesetBmp = mzmReadBmp(commonTilesetPath);
    if (commonTilesetBmp.width != GRAPHICS_TILE_WIDTH)
        throw new TypeError("Invalid tileset width, needs " + GRAPHICS_TILE_WIDTH + ", got " + commonTilesetBmp.width);
    if (commonTilesetBmp.height != COMMON_TILESET_HEIGHT)
        throw new TypeError("Invalid tileset height, needs " + COMMON_TILESET_Y + ", got " + commonTilesetBmp.height);
    let foregroundGraphicsBmp = mzmReadBmp(foregroundGraphicsPath);

    // FIXME Find where the first 64 tiles come from, likely bg0 or bg3, for now
    // just keep them clear.
    let tileset = mzmTilesetFromBmps([mzmCreateBmp(GRAPHICS_TILE_WIDTH, COMMON_TILESET_Y), commonTilesetBmp, foregroundGraphicsBmp], defaultCommonTilesetPalettes, defaultDoorsTilesetPalettes, palette);

    tilemap.addTileset(tileset);

    let tiles = fileContent["tiles"];

    let tileLayer = new TileLayer("tiles");
    tileLayer.width = TILESET_WIDTH;
    tileLayer.height = fileContent["rows"] * 2;
    let tileLayerEdit = tileLayer.edit();
    for (var y = 0; y < tileLayer.height; y++) {
        for (var x = 0; x < tileLayer.width; x++) {
            let tileData = tiles[x + y * tileLayer.width];
            let flags = 0;
            if ((tileData & 0x80000000) != 0) flags = flags | Tile.FlippedHorizontally;
            if ((tileData & 0x40000000) != 0) flags = flags | Tile.FlippedVertically;
            let tile = (tileData & 0x0fffffff);
            if (tile < 0 || tile >= tileset.tileCount)
                throw new TypeError("Invalid tile id: " + tile);
            tileLayerEdit.setTile(x, y, tileset.tile(tile), flags);
        }
    }
    tileLayerEdit.apply();
    tilemap.addLayer(tileLayer);

    return tilemap;
}

function mzmTilesetWrite(tilemap, filename)
{
    let palettes = tilemap.property("palettes");

    let tileLayer = tilemap.layerAt(0);
    let tiles = new Array();
    for (var y = 0; y < tileLayer.height; y++) {
        for (var x = 0; x < tileLayer.width; x++) {
            let cell = tileLayer.cellAt(x, y);
            let tile = cell.tileId;
            if (tile < 0) tile = 0;
            if (cell.flippedHorizontally) tile = tile | 0x80000000;
            if (cell.flippedVertically) tile = tile | 0x40000000;
            tiles.push(tile);
        }
    }

    let foregroundGraphicsBmp = tilemap.property("foregroundGraphics");

    let content = {
        palettes: palettes,
        tiles: tiles,
        tileset: foregroundGraphicsBmp
    };

    let file = new BinaryFile(filename, BinaryFile.WriteOnly);
    file.write(JSON.stringify(content, function(key, val) {
        if (!Number.isInteger(val))
            return val;

        let array = new Uint32Array(1);
        array[0] = val;
        return array[0];
    }, 2));
    file.commit();
}

const mzmTilesetFormat =
{
    name: 'MZM Tileset',
    extension: 'mts',
    read: mzmTilesetRead,
    write: mzmTilesetWrite,
};

tiled.registerMapFormat('MZM Tileset', mzmTilesetFormat);

function mzmBackgroundRead(filename)
{
    let file = new BinaryFile(filename);
    let fileContent = JSON.parse(file.readAll().toString());
    file.close();

    let tilemap = new TileMap();
    tilemap.setSize(fileContent["width"], fileContent["height"]);
    tilemap.setTileSize(8, 8);
    tilemap.orientation = TileMap.Orthogonal;

    let tilemapTileset = tiled.filePath(fileContent["tileset"]);
    tilemap.setProperty("tileset", tilemapTileset);

    let tilesetPath = FileInfo.joinPaths(filename, "..", tilemapTileset);
    let tileset = tiled.mapFormatForFile(tilesetPath).read(tilesetPath);

    let palettePath = tileset.property("palette");
    let tilemapPalettes = tiled.tilesetFormatForFile(palettePath).read(palettePath).property("colors");

    let defaultCommonTilesetPalettes = mzmGimpPaletteRead(defaultCommonTilesetPalettesPath, true);
    let defaultDoorsTilesetPalettes = mzmGimpPaletteRead(defaultDoorsTilesetPalettesPath, true);

    let graphicsRelPath = tileset.property("backgroundGraphics");
    let graphicsPath = FileInfo.joinPaths(tilesetPath, "..", graphicsRelPath);
    let graphicsBmp = mzmReadBmp(graphicsPath);

    let graphicsTileset = mzmTilesetFromBmps([mzmCreateBmp(GRAPHICS_TILE_WIDTH, 1024 * GRAPHICS_TILE_HEIGHT - graphicsBmp.height), graphicsBmp], defaultCommonTilesetPalettes, defaultDoorsTilesetPalettes, tilemapPalettes);

    tilemap.setProperty("backgroundGraphics", graphicsRelPath);
    tilemap.addTileset(graphicsTileset);

    let tiles = fileContent["tiles"];

    let tileLayer = new TileLayer("tiles");
    tileLayer.width = fileContent["width"];
    tileLayer.height = fileContent["height"];
    let tileLayerEdit = tileLayer.edit();
    for (var y = 0; y < tileLayer.height; y++) {
        for (var x = 0; x < tileLayer.width; x++) {
            let tileData = tiles[x + y * tileLayer.width];
            let flags = 0;
            if ((tileData & 0x0400) != 0) flags = flags | Tile.FlippedHorizontally;
            if ((tileData & 0x0800) != 0) flags = flags | Tile.FlippedVertically;
            let tileId = tileData & 0x03ff;
            let tilePalette = (tileData & 0xf000) >> 12;
            let tile = ((tileId) << 4) + tilePalette;
            // FIXME Somehow 17 tiles are missing from the graphics.
            tile += 17 << 4;
            if (tile < 0 || tile >= graphicsTileset.tileCount)
                throw new TypeError("Invalid tile id: " + tile);
            tileLayerEdit.setTile(x, y, graphicsTileset.tile(tile), flags);
        }
    }
    tileLayerEdit.apply();
    tilemap.addLayer(tileLayer);

    return tilemap;
}

function mzmBackgroundWrite(tilemap, filename)
{
    let palettes = tilemap.property("palettes");

    let tileLayer = tilemap.layerAt(0);
    let tiles = new Array();
    for (var y = 0; y < tileLayer.height; y++) {
        for (var x = 0; x < tileLayer.width; x++) {
            let cell = tileLayer.cellAt(x, y);
            let tile = cell.tileId;
            if (tile < 0) tile = 0;
            if (cell.flippedHorizontally) tile = tile | 0x80000000;
            if (cell.flippedVertically) tile = tile | 0x40000000;
            tiles.push(tile);
        }
    }

    let backgroundGraphicsBmp = tilemap.property("backgroundGraphics");

    let content = {
        palettes: palettes,
        tiles: tiles,
        tileset: backgroundGraphicsBmp
    };

    let file = new BinaryFile(filename + "2", BinaryFile.WriteOnly);
    file.write(JSON.stringify(content, function(key, val) {
        if (!Number.isInteger(val))
            return val;

        let array = new Uint32Array(1);
        array[0] = val;
        return array[0];
    }, 2));
    file.commit();
}

const mzmBackgroundFormat =
{
    name: 'MZM Background',
    extension: 'mbg',
    read: mzmBackgroundRead,
    write: mzmBackgroundWrite,
};

tiled.registerMapFormat('MZM Background', mzmBackgroundFormat);

function mzmGimpPaletteTilesetRead(filename)
{
    let hexColorTable = mzmGimpPaletteRead(filename);

    let tileset = new Tileset("Palette");
    tileset.setProperty("colors", hexColorTable);

    return tileset;
}

function mzmGimpPaletteTilesetWrite(tileset, filename)
{
    let file = new BinaryFile(filename + "2", BinaryFile.WriteOnly);
    file.write("GIMP Palette\n#\n");

    let colors = tileset.property("colors");
    for (let i = 0; i < colors.length; i++) {
        let color = mzmColor(colors[i].toString());
        file.write(color.red + " " + color.green + " " + color.blue + " Untitled\n");
    }

    file.commit();
}

const mzmGimpPaletteTilesetFormat =
{
    name: 'Gimp Palette',
    extension: 'gpl',
    read: mzmGimpPaletteTilesetRead,
    write: mzmGimpPaletteTilesetWrite,
};

tiled.registerTilesetFormat('Gimp Palette', mzmGimpPaletteTilesetFormat);
