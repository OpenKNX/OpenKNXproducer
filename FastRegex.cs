using System.Text.RegularExpressions;

namespace OpenKNXproducer
{
    public static partial class FastRegex
    {
        [GeneratedRegex(@"Id=""M-00FA_A-[0-9A-F]{4}-([0-9A-F]{2})-")]
        public static partial Regex ApplicationId();

        [GeneratedRegex("(_O-|_UP-|_P-|_R-)")]
        public static partial Regex ParamAndComobjectRef();

        [GeneratedRegex("(_UP-|_P-)")]
        public static partial Regex ParamAndComobjectRefRef();

        [GeneratedRegex("-[0-9A-F]{4}-[0-9A-F]{2}-[0-9A-F]{4}")]
        public static partial Regex IdNamespace();

        [GeneratedRegex(@"%[A-Za-z0-9\-_]*%")]
        public static partial Regex ConfigName();

        [GeneratedRegex(@"(//[ \t]*)?function[ \t\t]*([A-Za-z0-9_]*)\s*\(")]
        public static partial Regex ScriptMethodName();

        // complete IPv4 address, each part has to be between 0 and 255
        [GeneratedRegex(@"^((25[0-5]|2[0-4][0-9]|[01]?[0-9]?[0-9])\.){3}(25[0-5]|2[0-4][0-9]|[01]?[0-9]?[0-9])\z")]
        public static partial Regex IpAddress();

        // this was sufficient for an IP address before producer 4.5.0
        [GeneratedRegex(@"\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}")]
        public static partial Regex IpAddressBefore450();

        [GeneratedRegex("<\\?xml-model.* href=\"(.*.xsd)\" ")]
        public static partial Regex XmlSchema();

        [GeneratedRegex(@"%(C{1,4})(\*\d{1,3})?([\+\-]\d{1,4})?%")]
        public static partial Regex ChannelNumberPattern();

        [GeneratedRegex(@"%(Z{1,4})%")]
        public static partial Regex ChannelLetterPattern();

        [GeneratedRegex(@"%!K(\d{1,3})!C(\d{1,4})!(\w*)!%")]
        public static partial Regex KoTemplateFinal();

        [GeneratedRegex(@"%K(\d{1,3})%")]
        public static partial Regex KoTemplate();

        [GeneratedRegex(@"!?\[.*\]\(.*\)")]
        public static partial Regex LinkPattern();

        [GeneratedRegex("[^a-zA-Z0-9-_ ÄäÖöÜüß\\n]")]
        public static partial Regex DocChapterId();

        [GeneratedRegex("--*")]
        public static partial Regex DocChapterWhitespaces();

        [GeneratedRegex("[#*]")]
        public static partial Regex DocChapterName();

        [GeneratedRegex(@"\[([^\]]*)\]\([^)]*\)")]
        public static partial Regex DocLink();

        [GeneratedRegex("<!--\\s*DOC\\s*(HelpContext=\"(.*)\")?\\s*-->")]
        public static partial Regex DocStart();

        [GeneratedRegex("<!--\\s*DOCEND\\s*-->")]
        public static partial Regex DocEnd();

        [GeneratedRegex("<!--\\s*DOC\\s*(Skip=\"(.*)\")\\s*-->")]
        public static partial Regex DocSkip();

        [GeneratedRegex("<!--\\s*DOCCONTENT")]
        public static partial Regex DocContentStart();

        [GeneratedRegex("\\s*DOCCONTENT\\s*-->")]
        public static partial Regex DocContentEnd();

        [GeneratedRegex("^(?=\\s*<!--\\s)(?:(?!DOC).)*$")]
        public static partial Regex DocCommentStart();

        [GeneratedRegex(".*-->\\s*")]
        public static partial Regex DocCommentEnd();

        [GeneratedRegex(@"##(#?#?#?)\s*\*\*(.*)\*\*")]
        public static partial Regex DocCleanupTitle();

        [GeneratedRegex(@"""version""\s*:\s*""[^""]*""")]
        public static partial Regex LibraryJsonVersion();

        [GeneratedRegex(@"calcMessage\s*\(\s*""([^""]*)""\s*\)")]
        public static partial Regex JavaScriptCalcMessageId();

        [GeneratedRegex(@"^[A-Za-z0-9_. \\]*\z")]
        public static partial Regex BaggagePath();
    }
}
