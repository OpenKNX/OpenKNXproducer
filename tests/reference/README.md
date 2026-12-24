# Reference tests

These tests show whether a change in OpenKNXproducer changes its output for real applications.
They run `create` for pinned versions of some OAMs (see `oams.json`) and compare the result with a stored reference.

They detect **changes**, not errors: a bug which already existed when the reference was created is part of the reference.

## Usage

```powershell
./tests/reference/Test-Reference.ps1                     # all OAMs
./tests/reference/Test-Reference.ps1 -Name StateEngine   # just one
```

Requirements are git, the .NET SDK, internet access for the first run and `OpenKNX.Toolbox.Sign` next to this repository.
The exit code is 0 if everything is identical, otherwise 1.

## What is compared

| File in `expected/<OAM>` | Content |
|---|---|
| `knxprod.h` | generated header file |
| `checks.txt` | errors and warnings of the sanity checks |
| `debug.xml.sha256` | hash of the generated `debug.xml` (the file itself is too big for git) |

`ToolVersion` and the timestamps of baggages (`TimeInfo`) are ignored. The `knxprod` file and the exit code of the producer are not compared, because they depend on the installed ETS. XSD validation is switched off.

## If there are differences

Output of the last run is in `.cache/actual/<OAM>`, including the full `debug.xml` and the console output.

- **Not intended:** the change has a side effect, fix it.
- **Intended:** run the script with `-Update` and commit the changed files in `expected` together with the change.

A diff of `debug.xml` needs the full reference document in `.cache/expected`. It is stored by each successful run. If it is missing, check out the commit which last changed `expected`, run the script once, and switch back.

## Sources

The script downloads the OAMs and their modules (commits from the `dependencies.txt` of the OAM) from GitHub to `.cache`. Your own OAM and OFM directories are neither used nor changed. `.cache` can be deleted at any time.
