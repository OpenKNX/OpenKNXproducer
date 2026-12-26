using System.Text;
using System.Text.RegularExpressions;

namespace OpenKNXproducer
{
    public class ParseDocumentation
    {

        static readonly Dictionary<string, string> sCharReplace = new() { { " ", "-" }, { "\n", "-" }, { "Ä", "Ae" }, { "ä", "ae" }, { "Ö", "Oe" }, { "ö", "oe" }, { "Ü", "Ue" }, { "ü", "ue" }, { "ß", "ss" } };
        public static string GetChapterId(string iLine, string iPraefix)
        {
            // get rid of forbidden characters
            string lResult = FastRegex.DocChapterId().Replace(iLine, "");
            // get rid of whitespaces at start and end
            lResult = lResult.Trim();
            foreach (var lEntry in sCharReplace)
                lResult = lResult.Replace(lEntry.Key, lEntry.Value);
            if (iPraefix != "") lResult = iPraefix + "-" + lResult;
            lResult = FastRegex.DocChapterWhitespaces().Replace(lResult, "-");
            return lResult;
        }

        private static string GetChapterName(string iLine)
        {
            string lResult = FastRegex.DocChapterName().Replace(iLine, "").Trim();
            return lResult;
        }

        private static int CountCharAtStart(string iLine, char iChar)
        {
            int lResult = 0;
            foreach (var lChar in iLine.ToCharArray())
            {
                if (lChar == iChar)
                    lResult++;
                else
                    break;
            }
            if (lResult == 0) lResult = 10;
            return lResult;
        }

        // line number and text of all help texts, the file name is not case sensitive in Windows
        static readonly Dictionary<string, (int Line, string Text)> sHelpTexts = new(StringComparer.OrdinalIgnoreCase);

        private static void WriteBaggage(string iPath, string iFileName, StringBuilder iBaggage, int iLineNumber)
        {
            // ensure right extension
            string lBaggage = iBaggage.ToString();
            lBaggage = FastRegex.DocLink().Replace(lBaggage, "$1");
            iFileName = Path.ChangeExtension(iFileName, "md");
            if (sHelpTexts.TryGetValue(iFileName, out var lOther) && lOther.Text.TrimEnd() != lBaggage.TrimEnd())
                Console.WriteLine("--> WARN: Help text {0} of line {1} replaces a different help text of line {2}, use HelpContext to get different names", iFileName, iLineNumber, lOther.Line);
            sHelpTexts[iFileName] = (iLineNumber, lBaggage);
            File.WriteAllText(Path.Combine(iPath, iFileName), lBaggage, Encoding.UTF8);
        }

        public static int ExportBaggages(string iWorkingDir, string iBaggageDir, string iDocFileName, string iPraefix)
        {
            // we read all lines of doc file
            string lBaggageFileName = "";
            string lChapterName = "";
            int lLineNumber = 0;
            Match lMatch;
            StringBuilder lBaggage = new();

            // read all lines into memory and add an extra empty line for internal processing
            var lLines = new Queue<string>(File.ReadAllLines(iDocFileName));
            lLines.Enqueue(""); // extra newline-equivalent line
            int lLineCount = lLines.Count;
            
            int lActiveDoc = 0;
            int lActiveSkip = 0;
            bool lActiveContent = false;
            bool lActiveComment = false;
            bool lActiveCode = false;

            string lLine = "";
            while (lLines.Count > 0)
            {
                if (lActiveSkip < 0)
                    lActiveSkip = 0;
                else
                    lLine = lLines.Dequeue();
                // skip n lines, we use this from external command or internally
                if (lActiveSkip > 0)
                {
                    lActiveSkip--;
                    continue;
                }
                if (lActiveSkip == 0)
                {
                    lMatch = FastRegex.DocSkip().Match(lLine);
                    if (lMatch.Success)
                    {
                        if (!int.TryParse(lMatch.Groups[2].Value, out lActiveSkip) || lActiveSkip < 0)
                            throw new DocumentException($"DOC Skip in line {lLineCount - lLines.Count} needs a number of lines, value is '{lMatch.Groups[2].Value}'");
                        continue;
                    }
                }
                // skip commented lines
                if (!lActiveComment)
                {
                    lMatch = FastRegex.DocCommentStart().Match(lLine);
                    lActiveComment = lMatch.Success;
                }
                if (lActiveComment)
                {
                    if (!lActiveContent)
                    {
                        lMatch = FastRegex.DocContentStart().Match(lLine);
                        if (lMatch.Success)
                        {
                            lActiveContent = true;
                            continue;
                        }
                    }
                    if (lActiveContent)
                    {
                        lMatch = FastRegex.DocContentEnd().Match(lLine);
                        if (lMatch.Success)
                        {
                            lActiveContent = false;
                            continue;
                        }
                    }
                    lMatch = FastRegex.DocCommentEnd().Match(lLine);
                    if (lMatch.Success)
                    {
                        lActiveComment = false;
                        lActiveContent = false;
                    }
                    if (!lActiveContent)
                        continue;
                }
                // process document lines
                lMatch = FastRegex.DocStart().Match(lLine);
                if (lMatch.Success)
                {
                    if (lActiveDoc > 0)
                    {
                        // we have a new chapter, but the old is still active, we save the old one
                        lActiveDoc = 0;
                        Console.WriteLine();
                        Console.WriteLine();
                        Console.WriteLine(lBaggageFileName);
                        WriteBaggage(iBaggageDir, lBaggageFileName, lBaggage, lLineNumber);
                        lBaggage.Clear();
                    }
                    lActiveCode = false;
                    lLineNumber = lLineCount - lLines.Count;
                    // we expect a chapter header line starting with a number of '#', there might be empty lines before
                    int lEmptyLines = lLines.TakeWhile(string.IsNullOrWhiteSpace).Count();
                    if (lLines.ElementAtOrDefault(lEmptyLines)?.StartsWith('#') == true)
                        while (lEmptyLines-- > 0) lLines.Dequeue();
                    lLine = lLines.Count > 0 ? lLines.Dequeue() : "";
                    lActiveDoc = CountCharAtStart(lLine, '#');

                    // calculate baggages filename
                    if (lMatch.Groups.Count == 3 && lMatch.Groups[2].Value != "")
                    {
                        lBaggageFileName = GetChapterId(lMatch.Groups[2].Value, iPraefix);
                        // Add chapter start for non chapter blocks
                        if (lLine.StartsWith("#"))
                            lChapterName = GetChapterName(lLine);
                        else
                        {
                            lChapterName = GetChapterName(lMatch.Groups[2].Value);
                            lActiveSkip = -1;
                        }
                    }
                    else if (lLine.StartsWith("#"))
                    {
                        // name is extracted from title
                        lBaggageFileName = GetChapterId(lLine, iPraefix);
                        lChapterName = GetChapterName(lLine);
                    }
                    else
                    {
                        // there is no name for this chapter, the current line might be the next command
                        Console.WriteLine("--> WARN: No help text for <!-- DOC --> in line {0}, there is neither a HelpContext nor a chapter title after it", lLineNumber);
                        lActiveDoc = 0;
                        lActiveSkip = -1;
                        continue;
                    }
                    Console.ForegroundColor = ConsoleColor.DarkCyan;
                    Console.WriteLine("--> {0}.md", lBaggageFileName);
                    Console.WriteLine();
                    string lChapterNameFormatted = $"### {lChapterName}";
                    lBaggage.AppendLine(lChapterNameFormatted);
                    lBaggage.AppendLine();
                    Console.ForegroundColor = ConsoleColor.Yellow;
                    Console.WriteLine(lChapterNameFormatted);
                    Console.WriteLine();
                    Console.ResetColor();
                    // the empty line after the title is already written
                    if (lLine.StartsWith('#') && lLines.Count > 1 && string.IsNullOrWhiteSpace(lLines.Peek())) lLines.Dequeue();
                    continue;
                }
                else if (lActiveDoc > 0)
                {
                    // a '#' within a code block is not a title
                    if (lLine.TrimStart().StartsWith("```")) lActiveCode = !lActiveCode;
                    lMatch = FastRegex.DocEnd().Match(lLine);
                    if (lLines.Count == 0 || lMatch.Success || (!lActiveCode && lLine.StartsWith('#') && lActiveDoc >= CountCharAtStart(lLine, '#')))
                    {
                        // chapter is ended
                        lActiveDoc = 0;
                        Console.WriteLine("");
                        Console.WriteLine("");
                        Console.WriteLine("");
                        WriteBaggage(iBaggageDir, lBaggageFileName, lBaggage, lLineNumber);
                        lBaggage.Clear();
                        continue;
                    }
                    if (!lActiveContent)
                    {
                        lMatch = FastRegex.DocContentStart().Match(lLine);
                        if (lMatch.Success)
                        {
                            lActiveContent = true;
                            continue;
                        }
                    }
                    if (lActiveContent)
                    {
                        lMatch = FastRegex.DocContentEnd().Match(lLine);
                        if (lMatch.Success)
                        {
                            lActiveContent = false;
                            continue;
                        }
                    }
                }

                if (lActiveDoc > 0 && lActiveSkip == 0)
                {
                    lMatch = FastRegex.DocCleanupTitle().Match(lLine);
                    if (lMatch.Success)
                        lLine = lLine.Replace("**", "");
                    lBaggage.AppendLine(lLine);
                    Console.WriteLine(lLine);
                }
            }
            return 0;
        }
    }
}