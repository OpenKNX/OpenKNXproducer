<!-- Documentation without errors: contains all commands which are described in the manual. This line is not part of any help text. -->
# Document

Text without DOC is not exported.

<!-- DOC -->
## **Präsenz (außen)**

Text with a [link](#target) and **bold** words.

### Subchapter

A subchapter belongs to the chapter.

## Next chapter

Text of a chapter without DOC is not exported.

<!-- DOC HelpContext="Own name" -->
## Title is replaced

Text of Own name.

<!-- DOC HelpContext="Paragraph" -->
Just this paragraph is exported.

### Subchapter of a paragraph

A paragraph ends with any title.

<!-- DOC -->
## Skip

First line.
<!-- DOC Skip="2" -->
Skipped line 1.
Skipped line 2.
Last line.

<!-- DOC -->
## End

Text before DOCEND.
<!-- DOCEND -->
Text after DOCEND is not exported.

<!-- DOC HelpContext="Hidden text" -->
<!-- DOCCONTENT
This text is not visible in the documentation.
DOCCONTENT -->

<!-- DOC -->
### Last chapter

Text at the end of the file.
