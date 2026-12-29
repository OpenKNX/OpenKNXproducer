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

// shows why nothing was done
function BASE_hwReport(device, progress, text) {
    BASE_hwParam(device, "BASE_HwResult").value = text.substring(0, 200);
    BASE_hwProgress(progress, 100, text);
}

// sets dropdown and message after the error e, all other values are the old ones
function BASE_hwFailed(device, progress, e, key, fallback, pending) {
    var select = BASE_hwParam(device, "BASE_HwDevice");
    var text = BASE_hwError(e);
    // ETS throws AbortActivityCalculationException, if the user answers "no" to the question about group addresses
    var aborted = text.indexOf("AbortActivityCalculationException") >= 0;
    // the message on the page may be cut off
    if (!aborted)
        Log.error("Hardware: " + text);
    if (pending && !aborted) {
        // the dropdown differs from the applied device now, so the page shows its hint
        select.value = key;
        BASE_hwReport(device, progress, pending);
        return;
    }
    // an update may have removed the previous device, then the dropdown has no such entry
    select.value = BASE_hwDevices[fallback] ? fallback : 0;
    BASE_hwReport(device, progress, aborted ? "Abgebrochen, es wurde nichts geändert."
        : "Fehler, alte Werte und Auswahl wiederhergestellt. Grund: " + text);
}

// takes over the values of the device with the dropdown value key, after an abort the dropdown shows fallback.
// verb is used in the messages of success, pending is the message if ETS refuses the values during an online action
function BASE_hwTake(device, progress, key, fallback, verb, pending) {
    var hardware = BASE_hwDevices[key];

    BASE_hwProgress(progress, 10, hardware.name + " wird übernommen...");
    var changes = [];
    try {
        // values of the device or the default, so no old value remains if the device changes
        for (var name in BASE_hwDefaults) {
            var value = hardware.values[name];
            BASE_hwSet(device, name, value === undefined ? BASE_hwDefaults[name] : value, changes);
        }
        var count = changes.length;
        // nothing to do, if the user has selected the device
        BASE_hwSet(device, "BASE_HwDevice", key, changes);
        BASE_hwSet(device, "BASE_HwAppliedState", hardware.state, changes);
        BASE_hwSet(device, "BASE_HwAppliedDevice", key, changes);
        BASE_hwParam(device, "BASE_HwResult").value = hardware.name + " " + verb + ", " + count + " Werte geändert.";
    } catch (e) {
        // if this fails, the error is passed on to ETS, which reverts everything
        BASE_hwRestore(device, changes);
        BASE_hwFailed(device, progress, e, key, fallback, pending);
        return;
    }
    BASE_hwProgress(progress, 100, hardware.name + " " + verb + ".");
}

// button "Werte aus gewählter Hardware übernehmen"
function BASE_hwApply(device, online, progress, context) {
    var key = Number(BASE_hwParam(device, "BASE_HwDevice").value);
    var previous = Number(BASE_hwParam(device, "BASE_HwAppliedDevice").value);
    if (!BASE_hwDevices[key])
        throw new Error("Hardware: keine Daten zu Nummer " + key);
    BASE_hwTake(device, progress, key, previous, "übernommen");
}

// button "Vom Gerät lesen": asks the device for its hardware and takes over its values.
// Errors are not passed on to ETS, otherwise ETS also reverts the message.
function BASE_hwRead(device, online, progress, context) {
    var previous = Number(BASE_hwParam(device, "BASE_HwDevice").value);
    var resp;

    BASE_hwProgress(progress, 1, "Frage das Gerät...");
    try {
        online.connect();
        try {
            resp = online.invokeFunctionProperty(158, 4, [0]);
        } finally {
            // the connection is closed before any parameter is written, an answer counts even if this fails
            try { online.disconnect(); } catch (e) { }
        }
    } catch (e) {
        BASE_hwReport(device, progress, BASE_hwNoAnswer() + " Grund: " + BASE_hwError(e));
        return;
    }

    // resp may be a byte array of .NET, so there are just length and []
    // [0, format version, DEVICE_NO high, DEVICE_NO low, check number of info high, low], without DEVICE_NO just [1]
    if (resp && resp.length >= 1 && resp[0] != 0) {
        BASE_hwReport(device, progress, "Die Firmware nennt keine Gerätenummer. Es wurde nichts geändert.");
        return;
    }
    var number = (resp && resp.length >= 6) ? resp[2] * 256 + resp[3] : 0;
    // 0 is no device number, it must not select "Alles"
    if (!number) {
        BASE_hwReport(device, progress, BASE_hwNoAnswer());
        return;
    }

    // same value as in the dropdown
    var key = number + (resp[4] * 256 + resp[5]) * 65536;
    if (!BASE_hwDevices[key]) {
        var hex = "000" + number.toString(16).toUpperCase();
        hex = "0x" + hex.substring(hex.length - 4);
        var text = "Das Gerät mit der Nummer " + hex + " steht nicht in der Liste.";
        for (var other in BASE_hwDevices)
            if (BASE_hwDevices[other].no == number)
                text = "Von Gerät " + hex + " steht diese Firmware-Variante nicht in der Liste.";
        BASE_hwReport(device, progress, text + " Es wurde nichts geändert.");
        return;
    }
    // ETS6 locks the device until the end of the online action, even without connection. Parameters may be written, but unlinking
    // group addresses is an error. Then the user has to press the other button, any other error appears there, too
    var pending = BASE_hwDevices[key].name + " erkannt. Bitte noch „Werte aus gewählter Hardware übernehmen“ drücken,"
        + " nur dort kann die ETS nach verknüpften Gruppenadressen fragen.";
    var started = false, finished = false;
    function BASE_hwReadTake() {
        started = true;
        BASE_hwTake(device, progress, key, previous, "gelesen und übernommen", pending);
        finished = true;
    }
    try {
        // one step for undo, ETS opens a transaction just for buttons without EventHandlerOnline
        device.withUndo("Hardware vom Gerät übernehmen", BASE_hwReadTake);
    } catch (e) {
        if (!started)
            BASE_hwReadTake(); // ETS before 6.1.1 has no withUndo
        else if (finished)
            BASE_hwFailed(device, progress, e, key, previous, pending); // error at the end of the transaction, ETS has reverted it
        else
            throw e;
    }
}

function BASE_hwNoAnswer() {
    return "Keine gültige Antwort vom Gerät. Ist es verbunden und die Firmware aktuell?";
}
