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

        /// <summary>
        /// Creates a help text for each chapter of the documentation which is marked with DOC
        /// </summary>
        public static int ExportBaggages(string iBaggageDir, string iDocFileName, string iPraefix)
        {
            new ParseDocumentation(iBaggageDir, iDocFileName, iPraefix).Export();
            return 0;
        }

        readonly string mBaggageDir;
        readonly string mPraefix;
        // all lines which are not processed yet
        readonly Queue<string> mLines;
        int mLineNumber = 0;

        // level of the current chapter, 0 if there is no current chapter
        int mLevel = 0;
        string mFileName = "";
        int mChapterLineNumber = 0;
        readonly StringBuilder mText = new();

        // the current line is part of a comment, a text just for the help (DOCCONTENT) or a code block
        bool mIsComment = false;
        bool mIsContent = false;
        bool mIsCode = false;

        // line number and text of all help texts, the file name is not case sensitive in Windows
        readonly Dictionary<string, (int Line, string Text)> mHelpTexts = new(StringComparer.OrdinalIgnoreCase);

        // the output contains all help texts, warnings are just visible at its end
        readonly List<string> mWarnings = new();

        private ParseDocumentation(string iBaggageDir, string iDocFileName, string iPraefix)
        {
            mBaggageDir = iBaggageDir;
            mPraefix = iPraefix;
            if (!File.Exists(iDocFileName)) throw new DocumentException($"Documentation file {iDocFileName} not found, please check name and path");
            mLines = new(File.ReadAllLines(iDocFileName));
        }

        private string ReadLine()
        {
            mLineNumber++;
            return mLines.Dequeue();
        }

        private void Export()
        {
            while (mLines.Count > 0)
            {
                string lLine = ReadLine();
                Match lMatch = FastRegex.DocSkip().Match(lLine);
                if (lMatch.Success)
                {
                    SkipLines(lMatch.Groups[2].Value);
                    continue;
                }
                if (IsComment(lLine)) continue;
                lMatch = FastRegex.DocStart().Match(lLine);
                if (lMatch.Success)
                {
                    SaveChapter();
                    StartChapter(lMatch.Groups[2].Value);
                }
                else if (mLevel > 0)
                {
                    if (IsChapterEnd(lLine))
                        SaveChapter();
                    else if (!IsContentCommand(lLine))
                        AddLine(lLine);
                }
            }
            SaveChapter();
            foreach (string lWarning in mWarnings)
                Console.WriteLine("--> WARN: {0}", lWarning);
        }

        private void SkipLines(string iCount)
        {
            if (!int.TryParse(iCount, out int lCount) || lCount < 0)
                throw new DocumentException($"DOC Skip in line {mLineNumber} needs a number of lines, value is '{iCount}'");
            while (lCount-- > 0 && mLines.Count > 0) ReadLine();
        }

        // Comments are not part of the help text, a line which contains DOC is never the start of a comment
        private bool IsComment(string iLine)
        {
            if (!mIsComment) mIsComment = FastRegex.DocCommentStart().IsMatch(iLine);
            if (!mIsComment) return false;
            if (FastRegex.DocCommentEnd().IsMatch(iLine))
            {
                mIsComment = false;
                mIsContent = false;
            }
            return !mIsContent;
        }

        // DOCCONTENT encloses a text which is just visible in the help, but not in the documentation
        private bool IsContentCommand(string iLine)
        {
            bool lIsCommand = (mIsContent ? FastRegex.DocContentEnd() : FastRegex.DocContentStart()).IsMatch(iLine);
            if (lIsCommand) mIsContent = !mIsContent;
            return lIsCommand;
        }

        private bool IsChapterEnd(string iLine)
        {
            // a '#' within a code block is not a title
            if (iLine.TrimStart().StartsWith("```")) mIsCode = !mIsCode;
            if (FastRegex.DocEnd().IsMatch(iLine)) return true;
            return !mIsCode && iLine.StartsWith('#') && mLevel >= CountCharAtStart(iLine, '#');
        }

        /// <param name="iHelpContext">Defines the file name, if it is empty, the file name is derived from the title</param>
        private void StartChapter(string iHelpContext)
        {
            mIsCode = false;
            mChapterLineNumber = mLineNumber;
            // we expect a title starting with a number of '#', there might be empty lines before
            string lTitle = "";
            int lEmptyLines = mLines.TakeWhile(string.IsNullOrWhiteSpace).Count();
            if (mLines.ElementAtOrDefault(lEmptyLines)?.StartsWith('#') == true)
            {
                while (lEmptyLines-- > 0) ReadLine();
                lTitle = ReadLine();
                // an empty line after the title is always written
                if (mLines.Count > 0 && string.IsNullOrWhiteSpace(mLines.Peek())) ReadLine();
            }
            else if (iHelpContext == "")
            {
                mWarnings.Add($"No help text for <!-- DOC --> in line {mChapterLineNumber}, there is neither a HelpContext nor a chapter title after it");
                return;
            }
            // a text without title ends with any title
            mLevel = CountCharAtStart(lTitle, '#');
            mFileName = GetChapterId(iHelpContext == "" ? lTitle : iHelpContext, mPraefix) + ".md";
            string lTitleLine = $"### {GetChapterName(lTitle == "" ? iHelpContext : lTitle)}";
            mText.AppendLine(lTitleLine);
            mText.AppendLine();
            Console.ForegroundColor = ConsoleColor.DarkCyan;
            Console.WriteLine("--> {0}", mFileName);
            Console.WriteLine();
            Console.ForegroundColor = ConsoleColor.Yellow;
            Console.WriteLine(lTitleLine);
            Console.WriteLine();
            Console.ResetColor();
        }

        private void AddLine(string iLine)
        {
            if (FastRegex.DocCleanupTitle().IsMatch(iLine)) iLine = iLine.Replace("**", "");
            mText.AppendLine(iLine);
            Console.WriteLine(iLine);
        }

        private void SaveChapter()
        {
            if (mLevel == 0) return;
            // links do not work in the help of ETS
            string lText = FastRegex.DocLink().Replace(mText.ToString(), "$1");
            if (mHelpTexts.TryGetValue(mFileName, out var lOther) && lOther.Text.TrimEnd() != lText.TrimEnd())
                mWarnings.Add($"Help text {mFileName} of line {mChapterLineNumber} replaces a different help text of line {lOther.Line}, use HelpContext to get different names");
            mHelpTexts[mFileName] = (mChapterLineNumber, lText);
            File.WriteAllText(Path.Combine(mBaggageDir, mFileName), lText, Encoding.UTF8);
            Console.WriteLine();
            Console.WriteLine();
            mText.Clear();
            mLevel = 0;
        }
    }
}
