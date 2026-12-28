using System.Buffers.Binary;

namespace OpenKNXproducer
{
    /// <summary>
    /// Reads the width of a picture from the header of the file, so no additional package is necessary
    /// </summary>
    static class ImageSize
    {
        // signature and start of the first chunk, which always has 13 bytes and starts with the width
        private static readonly byte[] sPngStart = [0x89, .. "PNG\r\n"u8, 0x1A, .. "\n"u8, 0, 0, 0, 13, .. "IHDR"u8];
        private const int cPngHeaderSize = 33; // including the check sum of the first chunk

        /// <returns>width in pixels, -1 if the file is neither PNG nor JPEG or if its header is damaged</returns>
        public static int GetWidth(string iFileName)
        {
            ReadOnlySpan<byte> lFile = File.ReadAllBytes(iFileName);
            int lWidth = lFile.StartsWith(sPngStart) ? GetPngWidth(lFile) : GetJpegWidth(lFile);
            return lWidth > 0 ? lWidth : -1;
        }

        private static int GetPngWidth(ReadOnlySpan<byte> iFile)
        {
            return iFile.Length >= cPngHeaderSize ? BinaryPrimitives.ReadInt32BigEndian(iFile[sPngStart.Length..]) : -1;
        }

        // The width is part of the frame header (SOF). In front of it there are any number of other segments, i.e. EXIF data,
        // which might contain a thumbnail with its own frame header
        private static int GetJpegWidth(ReadOnlySpan<byte> iFile)
        {
            if (iFile.Length < 2 || iFile[0] != 0xFF || iFile[1] != 0xD8) return -1;
            int lPos = 2;
            while (lPos < iFile.Length && iFile[lPos] == 0xFF)
            {
                // each marker may start with any number of fill bytes
                while (lPos < iFile.Length && iFile[lPos] == 0xFF) lPos++;
                if (lPos + 3 > iFile.Length) return -1;
                byte lMarker = iFile[lPos++];
                // TEM and RSTn have no content
                if (lMarker is 0x01 or (>= 0xD0 and <= 0xD7)) continue;
                // image data or end without a frame header
                if (lMarker is 0x00 or 0xD8 or 0xD9 or 0xDA) return -1;
                // C4, C8 and CC are no frame headers
                if (lMarker is >= 0xC0 and <= 0xCF and not (0xC4 or 0xC8 or 0xCC))
                    // length (2 bytes), precision (1), height (2), width (2)
                    return lPos + 7 <= iFile.Length ? BinaryPrimitives.ReadUInt16BigEndian(iFile[(lPos + 5)..]) : -1;
                int lLength = BinaryPrimitives.ReadUInt16BigEndian(iFile[lPos..]);
                if (lLength < 2) return -1;
                lPos += lLength;
            }
            return -1;
        }
    }
}
