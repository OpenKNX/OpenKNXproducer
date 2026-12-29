// Script of the hardware page, see doc/Hardwarekonfiguration.md. It is just used with a build JSON (<OAM>.build.json).
// ETS executes JScript (ES3): there is no let, const, arrow function or JSON object.
// OpenKNXproducer inserts the data in front of this script:
//   BASE_hwDefaults: defaults of all hardware parameters, {"SWA_VisibleChannels":4}
//   BASE_hwDevices:  devices by value of the dropdown, "0" is "Alles", name is the text of the dropdown,
//                    {"9472":{"no":9472,"info":"","name":"Shelly Plus 1","state":1499286368,"values":{"SWA_VisibleChannels":1}}}
// The name of a parameter ends with :n, if it has several ParameterRefs and the n-th is meant.

// ParameterCalculation of the url field of a device, context contains its url. It reverts each change of the user.
// It must not throw an exception, otherwise ETS also reverts a change of the dropdown.
function BASE_hwKeepUrl(input, output, context) {
    try {
        if (output.Output != context.Url)
            output.Output = context.Url;
    } catch (e) { }
}

function BASE_hwError(e) {
    return (e && e.message) ? e.message : String(e);
}

// progress is just available for buttons with EventHandlerOnline, otherwise it is undefined
function BASE_hwProgress(progress, percent, text) {
    if (!progress)
        return;
    progress.setText("Hardware: " + text);
    progress.setProgress(percent);
}

function BASE_hwParam(device, name) {
    var parts = name.split(":");
    var param = device.getParameterByName(parts[0]);
    if (param && parts.length > 1) {
        // the last two digits of the Id are the number of the ParameterRef
        var refId = param.parameterRefId;
        var suffix = (parts[1].length < 2 ? "0" : "") + parts[1];
        if (refId.slice(-2) != suffix)
            param = device.getParameterById(refId.slice(0, -2) + suffix);
    }
    if (!param)
        throw new Error("Parameter " + name + " fehlt");
    return param;
}

// sets a parameter just if its value changes and remembers the old value for BASE_hwRestore
function BASE_hwSet(device, name, value, changes) {
    var param = BASE_hwParam(device, name);
    var old = param.value;
    // a number has to be written as number, in a text ETS expects the decimal separator of its language
    var newValue = (typeof old == "number") ? Number(value) : String(value);
    if (typeof newValue == "number" && isNaN(newValue))
        throw new Error("Parameter " + name + ": " + value + " ist keine Zahl");
    if (old == newValue)
        return;
    changes.push([name, old]);
    param.value = newValue;
}

// writes the old values back in reverse order
function BASE_hwRestore(device, changes) {
    for (var i = changes.length - 1; i >= 0; i--)
        BASE_hwParam(device, changes[i][0]).value = changes[i][1];
}

// button "Werte aus gewählter Hardware übernehmen"
function BASE_hwApply(device, online, progress, context) {
    var select = BASE_hwParam(device, "BASE_HwDevice");
    var key = Number(select.value);
    var previous = Number(BASE_hwParam(device, "BASE_HwAppliedDevice").value);
    var hardware = BASE_hwDevices[key];
    if (!hardware)
        throw new Error("Hardware: keine Daten zu Nummer " + key);

    BASE_hwProgress(progress, 10, hardware.name + " wird übernommen...");
    var changes = [];
    try {
        // values of the device or the default, so no old value remains if the device changes
        for (var name in BASE_hwDefaults) {
            var value = hardware.values[name];
            BASE_hwSet(device, name, value === undefined ? BASE_hwDefaults[name] : value, changes);
        }
        var count = changes.length;
        BASE_hwSet(device, "BASE_HwAppliedState", hardware.state, changes);
        BASE_hwSet(device, "BASE_HwAppliedDevice", key, changes);
        BASE_hwParam(device, "BASE_HwResult").value = hardware.name + " übernommen, " + count + " Werte geändert.";
    } catch (e) {
        // if this fails, the error is passed on to ETS, which reverts everything
        BASE_hwRestore(device, changes);
        // an update may have removed the previous device, then the dropdown has no such entry
        select.value = BASE_hwDevices[previous] ? previous : 0;
        // ETS throws AbortActivityCalculationException, if the user answers "no" to the question about group addresses
        var text = BASE_hwError(e);
        text = text.indexOf("AbortActivityCalculationException") >= 0 ? "Abgebrochen, es wurde nichts geändert."
            : "Fehler, alte Werte und Auswahl wiederhergestellt. Grund: " + text;
        BASE_hwParam(device, "BASE_HwResult").value = text.substring(0, 200);
        BASE_hwProgress(progress, 100, text);
        return;
    }
    BASE_hwProgress(progress, 100, hardware.name + " übernommen.");
}
