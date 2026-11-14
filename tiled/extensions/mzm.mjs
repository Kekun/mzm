const BLOCKSET_WIDTH = 32;

const PALETTES_COUNT = 16;
const PALETTE_LENGTH = 16;

const COMMON_TILESET_Y = 64 * 8;
const COMMON_TILESET_HEIGHT = 128 * 8;
const TILESET_Y = COMMON_TILESET_Y + COMMON_TILESET_HEIGHT;

const defaultCommonTilesetPalettesPath = FileInfo.joinPaths(tiled.projectFilePath, "..", "tilesets", "default_common.pal.mzm");
const defaultDoorsTilesetPalettesPath = FileInfo.joinPaths(tiled.projectFilePath, "..", "tilesets", "default_doors.pal.mzm");
const commonTilesetPath = FileInfo.joinPaths(tiled.projectFilePath, "..", "tilesets", "tileset_common.bmp");

function mzmToHex(number) {
    let hex = number.toString(16);
    if (hex.length != 1 && hex.length != 2)
        throw new TypeError("Invalid number: " + number);

    return hex.length == 2 ? hex : "0" + hex;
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
        let hexRed = mzmToHex(colorTable[color * 4 + 2]);
        let hexGreen = mzmToHex(colorTable[color * 4 + 1]);
        let hexBlue = mzmToHex(colorTable[color * 4 + 0]);
        let hexColor = (color == 0 ? "#00" : "#") + hexRed + hexGreen + hexBlue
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
    let colorTable = new Array();

    commonPalettes[0].forEach(function(color) {
        colorTable.push(color.toString());
    });

    doorsPalettes[0].forEach(function(color) {
        colorTable.push(color.toString());
    });

    // Add the remaining 14 palettes.
    // For some reason flat() and flatMap() aren't available.
    tilesetPalettes.forEach(function(palette) {
        palette.forEach(function(color) {
            colorTable.push(color.toString());
        });
    });

    return colorTable;
}

function mzmTilesetFromBmp(commonBmp, bmp, commonPalettes, doorsPalettes, tilesetPalettes)
{
    if (commonBmp.width != 8)
        throw new TypeError("Invalid tileset width, needs 8: " + commonBmp.width);
    if (commonBmp.height != COMMON_TILESET_HEIGHT)
        throw new TypeError("Invalid tileset height, needs " + COMMON_TILESET_Y + ": " + commonBmp.height);
    if (bmp.width != 8)
        throw new TypeError("Invalid tileset width, needs 8: " + bmp.width);
    if (bmp.height % 8 != 0)
        throw new TypeError("Invalid tileset height, needs multiple of 8: " + bmp.height);

    let tilesetWidth = bmp.width * PALETTES_COUNT;
    let tilesetHeight = COMMON_TILESET_Y + commonBmp.height + bmp.height;

    let image = new Image(tilesetWidth, tilesetHeight, Image.Format_Indexed8);

    let colorTable = mzmGetColorTable(commonPalettes, doorsPalettes, tilesetPalettes);
    image.setColorTable(colorTable);

    // FIXME Find where the first 64 tiles come from, likely bg0 or bg3, for now
    // just keep them clear.
    for (var y = 0; y < COMMON_TILESET_Y; y++) {
        for (var x = 0; x < 8; x++) {
            let index = 0;
            for (var palette = 0; palette < PALETTES_COUNT; palette++) {
                // Each palette is an 8 pixels column.
                image.setPixel(x + 8 * palette, y, index + palette * PALETTE_LENGTH);
            }
        }
    }

    // Drawn the common tileset's tiles
    for (var y = 0; y < commonBmp.height; y++) {
        for (var x = 0; x < commonBmp.width; x++) {
            // BMP has images stored upside-down.
            let invertedY = commonBmp.height - 1 - y;
            let index = commonBmp.pixels[x + (invertedY * commonBmp.width)];
            for (var palette = 0; palette < PALETTES_COUNT; palette++) {
                // Each palette is an 8 pixels column.
                image.setPixel(x + 8 * palette, y + COMMON_TILESET_Y, index + palette * PALETTE_LENGTH);
            }
        }
    }

    // Drawn the tileset's tiles
    for (var y = 0; y < bmp.height; y++) {
        for (var x = 0; x < bmp.width; x++) {
            // BMP has images stored upside-down.
            let invertedY = bmp.height - 1 - y;
            let index = bmp.pixels[x + (invertedY * bmp.width)];
            for (var palette = 0; palette < PALETTES_COUNT; palette++) {
                // Each palette is an 8 pixels column.
                image.setPixel(x + 8 * palette, y + TILESET_Y, index + palette * PALETTE_LENGTH);
            }
        }
    }

    let tileset = new Tileset("Tiles");
    tileset.setTileSize(8, 8);
    tileset.loadFromImage(image);

    return tileset;
}

function mzmBlocksetRead(filename)
{
    let file = new BinaryFile(filename);
    let fileContent = JSON.parse(file.readAll().toString());
    file.close();

    let tilemap = new TileMap();
    tilemap.setSize(BLOCKSET_WIDTH, fileContent["rows"] * 2);
    tilemap.setTileSize(8, 8);
    tilemap.orientation = TileMap.Orthogonal;

    let tilesetPalettes = fileContent["palettes"].map((palette) => palette.map((color) => tiled.color(color)));
    tilemap.setProperty("palettes", tilesetPalettes);

    let defaultCommonTilesetPalettesFile = new BinaryFile(defaultCommonTilesetPalettesPath);
    let defaultCommonTilesetPalettes = JSON.parse(defaultCommonTilesetPalettesFile.readAll().toString());
    defaultCommonTilesetPalettesFile.close();

    let defaultDoorsTilesetPalettesFile = new BinaryFile(defaultDoorsTilesetPalettesPath);
    let defaultDoorsTilesetPalettes = JSON.parse(defaultDoorsTilesetPalettesFile.readAll().toString());
    defaultDoorsTilesetPalettesFile.close();

    let commonTilesetBmp = mzmReadBmp(commonTilesetPath);

    let tilesetRelPath = fileContent["tileset"];
    let tilesetPath = FileInfo.joinPaths(filename, "..", tilesetRelPath);
    let tilesetBmp = mzmReadBmp(tilesetPath);

    let tileset = mzmTilesetFromBmp(commonTilesetBmp, tilesetBmp, defaultCommonTilesetPalettes, defaultDoorsTilesetPalettes, tilesetPalettes);

    tilemap.setProperty("tileset", tilesetRelPath);
    tilemap.addTileset(tileset);

    let tiles = fileContent["tiles"];

    let tileLayer = new TileLayer("tiles");
    tileLayer.width = BLOCKSET_WIDTH;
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

function mzmBlocksetWrite(tilemap, filename)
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

    let tilesetBmp = tilemap.property("tileset");

    let content = {
        palettes: palettes,
        tiles: tiles,
        tileset: tilesetBmp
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

const mzmBlocksetFormat =
{
    name: 'MZM Blockset (*.blk.mzm)',
    extension: 'blk.mzm',
    read: mzmBlocksetRead,
    write: mzmBlocksetWrite,
};

tiled.registerMapFormat('MZM Blockset', mzmBlocksetFormat);
