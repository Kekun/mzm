#include <stddef.h>
#include "tiled_collection.h"
#include "tiled_stream.h"

int tiledDecompRLE(const uint8_t* src, uint8_t* dst)
{
    const uint8_t* srcStart = src;
    uint8_t* dstStart = dst;

    for (int p = 0; p < 2; p++)
    {  // for each pass
        uint8_t* dstOffset = dstStart + p;
        bool readOneByte = tiledRead8(&src) == 1;
        while (true)
        {
            uint16_t amount;
            uint16_t compressedFlag;
            bool compressed;
            if (readOneByte)
            {
                amount = tiledRead8(&src);
                compressedFlag = 0x80;
            }
            else // Read two bytes
            {
                amount = tiledRead16Be(&src);
                compressedFlag = 0x8000;
            }
            if (amount == 0)
            {
                break;
            }

            compressed = (amount & compressedFlag) != 0;
            if (compressed)
            {
                amount ^= compressedFlag;
                uint8_t val = tiledRead8(&src);
                while (amount > 0)
                {
                    tiledSeek(&dst, dstOffset);
                    tiledWrite8(&dst, val);
                    dstOffset += 2;
                    amount--;
                }
            }
            else
            {
                while (amount > 0)
                {
                    uint8_t val = tiledRead8(&src);
                    tiledSeek(&dst, dstOffset);
                    tiledWrite8(&dst, val);
                    dstOffset += 2;
                    amount--;
                }
            }
        }
    }

    // compressed size
    return src - srcStart;
}

/*
int tiledCompRLE(ByteStream input, int length, ByteStream output)
{
    // assumes input stream starts at 0
    // assumes output stream has proper position
    int dstStart = output.Position;
    byte[] inputArr = input.Data;

    // do two passes for even and odd bytes
    for (int pass = 0; pass < 2; pass++)
    {
        // get counts of consecutive values
        List<byte> values = new List<byte>();
        List<int> counts = new List<int>();

        uint8_t prev = inputArr[pass];
        values.Add(prev);
        int count = 1;

        for (int i = pass + 2; i < length; i += 2)
        {
            uint8_t val = inputArr[i];
            if (val == prev)  // if consecutive values are equal
            {
                count++;
            }
            else  // if consecutive values are different
            {
                values.Add(val);
                counts.Add(count);
                prev = val;
                count = 1;
            }
        }
        counts.Add(count);

        // try each read length (1 or 2)
        byte[,] temp = new byte[2, length];
        int[] pos = { 0, 0 };

        for (int r = 0; r < 2; r++)
        {
            int minRunLen = 3 + r;
            int addVal = 0x80 << (8 * r);
            int maxRunLen = addVal - 1;
            List<byte> unique = new List<byte>();

            temp[r, pos[r]++] = (byte)(r + 1);  // write number of bytes to read

            for (int i = 0; i < values.Count; i++)  // for each value and its count
            {
                count = counts[i];
                if (count >= minRunLen)  // if the value's count is long enough for a run
                {
                    if (unique.Count > 0)  // if the value is preceded by unique values
                    {
                        if (r == 0) { temp[r, pos[r]++] = (byte)unique.Count; }
                        else
                        {
                            temp[r, pos[r]++] = (byte)(unique.Count >> 8);
                            temp[r, pos[r]++] = (byte)unique.Count;
                        }
                        foreach (uint8_t val in unique)
                        {
                            temp[r, pos[r]++] = val;
                        }
                        unique.Clear();
                    }
                    // add run length and value (multiple times if over max run length)
                    while (count > 0)
                    {
                        int currLen = addVal + Math.Min(count, maxRunLen);
                        if (r == 0) { temp[r, pos[r]++] = (byte)currLen; }
                        else
                        {
                            temp[r, pos[r]++] = (byte)(currLen >> 8);
                            temp[r, pos[r]++] = (byte)currLen;
                        }
                        temp[r, pos[r]++] = values[i];
                        count -= maxRunLen;
                    }
                }
                else  // if the value's count is too short for a run
                {
                    if (unique.Count + count > maxRunLen)  // if the total count would be too long for a run
                    {
                        if (r == 0) { temp[r, pos[r]++] = (byte)unique.Count; }
                        else
                        {
                            temp[r, pos[r]++] = (byte)(unique.Count >> 8);
                            temp[r, pos[r]++] = (byte)unique.Count;
                        }
                        foreach (uint8_t val in unique)
                        {
                            temp[r, pos[r]++] = val;
                        }
                        unique.Clear();
                    }
                    for (int j = 0; j < count; j++)
                    {
                        unique.Add(values[i]);
                    }
                }
            }
            // check if there were unique values at the end
            if (unique.Count > 0)
            {
                if (r == 0) { temp[r, pos[r]++] = (byte)unique.Count; }
                else
                {
                    temp[r, pos[r]++] = (byte)(unique.Count >> 8);
                    temp[r, pos[r]++] = (byte)unique.Count;
                }
                foreach (uint8_t val in unique)
                {
                    temp[r, pos[r]++] = val;
                }
                unique.Clear();
            }
            // write ending zero(s)
            temp[r, pos[r]++] = 0;
            if (r == 1) { temp[r, pos[r]++] = 0; }
        }
        // check which was shorter and copy to output
        int index = (pos[0] <= pos[1]) ? 0 : 1;
        int len = pos[index];

        for (int i = 0; i < len; i++)
        {
            tiledWrite8(&output, temp[index, i]);
        }
    }

    return output.Position - dstStart;
}
*/

int tiledDecompLZ77(const uint8_t* src, uint8_t* dst)
{
    // get length of decompressed data
    const uint8_t* srcStart = src;
    int remain = tiledRead32Le(&src) >> 8;

    // decompress
    while (remain > 0)
    {
        uint8_t cflag = tiledRead8(&src);
        for (int i = 0; i < 8; i++)
        {
            // uncompressed
            if ((cflag & 0x80) == 0)
            {
                uint8_t val = tiledRead8(&src);
                tiledWrite8(&dst, val);
                remain--;
            }
            // compressed
            else
            {
                uint8_t val1 = tiledRead8(&src);
                uint8_t val2 = tiledRead8(&src);
                int amountToCopy = (val1 >> 4) + 3;
                int window = ((val1 & 0xF) << 8) + val2 + 1;
                remain -= amountToCopy;
                tiledOverlappingCopy(&dst, amountToCopy, window);
            }
            if (remain <= 0)
            {
                return src - srcStart;
            }
            cflag <<= 1;
        }
    }
    return src - srcStart;
}

int tiledCompLZ77(const uint8_t* src, int length, uint8_t* dst)
{
    // preprocess (find all 3 uint8_t runs)
    TiledIntPtrDict* runs = tiledIntPtrDictNew((TiledCollectionFreeFunc)tiledIntArrayFree);
    for (int i = 0; i < length - 2; i++)
    {
        int triplet = src[i] | (src[i + 1] << 8) | (src[i + 2] << 16);

        TiledIntArray* indexes;
        if ((indexes = tiledIntPtrDictGet(runs, triplet)) != NULL)
        {
            tiledIntArrayAdd(indexes, i);
        }
        else
        {
            indexes = tiledIntArrayNew();
            tiledIntArrayAdd(indexes, i);
            tiledIntPtrDictAdd(runs, triplet, indexes);
        }
    }

    // assumes input stream starts at 0
    // assumes output stream has proper position
    int maxRunLen = 18;
    int windowSize = 0x1000;
    int source = 0;
    uint8_t* dstStart = dst;

    // write start of data
    tiledWrite8(&dst, 0x10);
    tiledWrite8(&dst, (uint8_t)length);
    tiledWrite8(&dst, (uint8_t)(length >> 8));
    tiledWrite8(&dst, (uint8_t)(length >> 16));

    while (source < length)
    {
        int flag = dst - dstStart;
        tiledWrite8(&dst, 0);

        for (int i = 0; i < 8; i++)
        {
            // get next three bytes
            if (source + 3 > length) { goto Uncompressed; }
            int triplet = src[source] | (src[source + 1] << 8) | (src[source + 2] << 16);

            TiledIntArray* indexes;
            if ((indexes = tiledIntPtrDictGet(runs, triplet)) != NULL)
            {
                // find start of indexes to check
                int j = 0;
                while (tiledIntArrayGet(indexes, j) < source - windowSize)
                {
                    j++;
                    if (j == tiledIntArrayLength(indexes)) { goto Uncompressed; }
                }

                // find longest run
                int longestRunLen = -1;
                int longestRunIndex = -1;

                for (; j < tiledIntArrayLength(indexes); j++)
                {
                    int index = tiledIntArrayGet(indexes, j);
                    if (index >= source - 1) { break; }

                    int run = 3;
                    while ((source + run < length) && (src[index + run] == src[source + run]) && (run < maxRunLen))
                    {
                        run++;
                    }

                    if (run > longestRunLen)
                    {
                        longestRunLen = run;
                        longestRunIndex = index;
                    }
                }

                if (longestRunIndex == -1)
                {
                    goto Uncompressed;
                }

                int runOffset = source - longestRunIndex - 1;
                tiledWrite8(&dst, (uint8_t)(((longestRunLen - 3) << 4) | (runOffset >> 8)));
                tiledWrite8(&dst, (uint8_t)runOffset);
                dstStart[flag] |= (uint8_t)(0x80 >> i);
                source += longestRunLen;
                goto End;
            }

        Uncompressed:
            tiledWrite8(&dst, src[source++]);

        End:
            if (source >= length) { break; }
        }
    }

    return dst - dstStart;
}
