import { runFile } from "./files.js";
import { isCode } from "./file_types.js";
import { onChange, goToPlace, showErrorRow } from "./editor.js";
import { refresh, saveAll, openFile, getActive, startWorkspace } from "./workspace.js";

const input = document.getElementById("input");
const runButton = document.getElementById("run");
const output = document.getElementById("output");
const error = document.getElementById("error");
const status = document.getElementById("status");

let isRunning = false;
// the code is already not the same as the one which was run
let isChanged = false;
// the place of the last error, the row is zero if there is no error
let errorName = "";
let errorRow = 0;
let errorColumn = 0;

function getStatus(result) {
    const parts = [];
    if (result.compile_time !== null) {
        parts.push(`compiled in ${result.compile_time} ms`);
    }
    if (result.run_time !== null) {
        parts.push(`ran for ${result.run_time} ms`);
    }
    if (result.exit_code !== null) {
        parts.push(`returned ${result.exit_code}`);
    }
    return parts.join(", ");
}

// the row is colored only in the file where the error is
function drawErrorRow() {
    if (errorRow !== 0 && getActive()?.name === errorName) {
        showErrorRow(errorRow);
    } else {
        showErrorRow(0);
    }
}

function setErrorPlace(name, row, column) {
    errorName = name;
    errorRow = row ?? 0;
    errorColumn = column ?? 0;
    // it can be clicked only if the place is known
    error.disabled = errorRow === 0;
    drawErrorRow();
}

function showError(message) {
    error.textContent = message.trimEnd();
    error.hidden = message === "";
}

function drawRunButton() {
    const name = getActive()?.name ?? "";
    runButton.disabled = isRunning || !isCode(name);
    runButton.title = "";
    if (!isCode(name)) {
        runButton.title = "Open a .yox file to run it";
    }
}

async function runCode() {
    if (runButton.disabled) {
        return;
    }
    const file = getActive();
    isRunning = true;
    drawRunButton();
    output.textContent = "";
    showError("");
    setErrorPlace("", null, null);
    status.textContent = "running…";
    try {
        await saveAll();
        isChanged = false;
        const result = await runFile(file.name, input.value,
            document.querySelector("input[name=mode]:checked").value);
        output.textContent = result.output;
        status.textContent = getStatus(result);
        showError(result.error);
        // the row of the error can be already different
        if (!isChanged) {
            setErrorPlace(result.file, result.row, result.column);
        }
        await refresh();
    } catch (problem) {
        status.textContent = "";
        showError(problem.message);
    }
    isRunning = false;
    drawRunButton();
}

document.addEventListener("keydown", (event) => {
    if (event.key === "Enter" && (event.metaKey || event.ctrlKey)) {
        event.preventDefault();
        runCode();
    }
});

runButton.addEventListener("click", runCode);
error.addEventListener("click", async () => {
    if (await openFile(errorName)) {
        goToPlace(errorRow, errorColumn);
    }
});
onChange(() => {
    isChanged = true;
    // the place of the error can be already different
    if (getActive().name === errorName) {
        setErrorPlace("", null, null);
    }
});

document.getElementById("shortcut").textContent = "Ctrl ↵";
if (navigator.platform.startsWith("Mac")) {
    document.getElementById("shortcut").textContent = "⌘ ↵";
}
startWorkspace(() => {
    drawRunButton();
    drawErrorRow();
});
