# Tests of the sanity checks

These tests show whether OpenKNXproducer still finds the errors it is supposed to find.
They run the producer for small documents with deliberate errors and compare all check messages and the exit code with a stored reference.

The [reference tests](../reference/README.md) use real applications, which contain (nearly) no errors. Therefore they do not notice if a check does not work anymore.

## Usage

```powershell
./tests/checks/Test-Checks.ps1                # all documents, takes a few seconds
./tests/checks/Test-Checks.ps1 -Name unions   # just one
```

Requirements are the .NET SDK, git and `OpenKNX.Toolbox.Sign` next to this repository. ETS and internet access are not necessary.
The exit code is 0 if everything is identical, otherwise 1.

## Files

| Directory | Content |
|---|---|
| `cases/check` | documents for the verb `check` |
| `cases/create` | documents for the verb `create`, if a check depends on modules, `op:version` or the header file |
| `cases/baggages` | markdown files for the verb `baggages`, which creates the help texts for ETS |
| `expected` | output of the checks and exit code for each document, for `baggages` also all created help texts |

- Each document starts with a comment which tells what is tested. Names of the elements describe the error.
- `*-old.xml` contains the same errors as the document without `-old`, but no `op:minOpenKNXproducerVersion`. Some checks behave differently for old documents.
- `valid.xml` and `limits.xml` have no errors, so there must not be any message.
- `stop-*.xml` contains errors which make further processing impossible: the producer stops with a clear message (exit code 2).
- For some documents there is also an expected `debug.xml`, because the checks change the document (values are corrected, comments are added and `op:` attributes are removed) or because the generated content is tested (`module-prefix`).
- For some documents there is an expected `<document>.build.proposal.json`, it is compared byte by byte (without build JSON the line endings are ignored). The output also names every written proposal (after the OAM, not the document) and every build JSON which was changed.
- `hardware-media` copies the pictures of `cases/create/Images` to its baggages. The output names all copied files, the name of a picture depends on its content. The `debug.xml` contains `TimeInfo="*"` instead of the time when a file was copied.
- `baggage-names` contains names which .NET and ETS sort differently. All files exist in `baggage-names.baggages`, files with "ok" in their names must not be reported.
- `hardware-no-registry` runs without the device registry `cases/create/lib/OGM-HardwareConfig`, the script hides it.
- `cases/create/Hardware.script.js` is a copy of the file in OGM-Common. If this repository exists next to this one, the script prints a note if both files differ.
- `header-signed` and `header-types` have an expected header file (`.h`), because the generated macros are tested.

`expected` contains the **current** behaviour, even where a message could be better. The exit codes of `check` are 1 for "no errors" and 0 for "errors".

## If there are differences

Output of the last run is in `.cache/actual`.

- **Not intended:** the change has a side effect, fix it.
- **Intended:** run the script with `-Update` and commit the changed files in `expected` together with the change.

## New tests

Add a document to `cases/check` or `cases/create` and run the script with `-Name <document> -Update`. Check the new file in `expected`: does it contain exactly the messages you want to see?

A document in `cases/create` needs at least one error, otherwise the producer tries to create a knxprod file and this requires ETS. If the `debug.xml` has to be compared, create an empty file `expected/<verb>/<document>.debug.xml` before. The same applies to the header file with `expected/<verb>/<document>.h` and to the hardware proposal with `expected/<verb>/<document>.build.proposal.json`.
