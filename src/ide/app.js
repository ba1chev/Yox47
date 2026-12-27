import { getCode, setCode, onChange, goToPlace, showErrorRow } from "./editor.js";

// the code stays in the browser when the page is closed
const SAVED_CODE = "yox47-code";
const FIRST_CODE = `struct_t Point {
    var int_t x = 1;
    var int_t y = 2;
};

func_t int_t sum(const struct_t Point p) {
    return p.x + p.y;
}

func_t int_t main() {
    var ostream_t out;
    // the other fields take their first values
    out << "sum = " << sum({5}) << '\\n';
    return 0;
}
`;

const input = document.getElementById("input");
const runButton = document.getElementById("run");
const output = document.getElementById("output");
const error = document.getElementById("error");
const status = document.getElementById("status");

// the place of the last error, the row is zero if there is no error
let errorRow = 0;
let errorColumn = 0;

function saveCode() {
    try {
        localStorage.setItem(SAVED_CODE, getCode());
    } catch {
        // the browser does not allow it, the editor works without it
    }
}

function loadCode() {
    try {
        return localStorage.getItem(SAVED_CODE) ?? FIRST_CODE;
    } catch {
        return FIRST_CODE;
    }
}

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

function showError(message, row, column) {
    errorRow = row ?? 0;
    errorColumn = column ?? 0;
    error.textContent = message.trimEnd();
    error.hidden = message === "";
    // it can be clicked only if the place is known
    error.disabled = errorRow === 0;
    showErrorRow(errorRow);
}

async function runCode() {
    if (runButton.disabled) {
        return;
    }
    runButton.disabled = true;
    output.textContent = "";
    showError("", null, null);
    status.textContent = "running…";
    // the row of the error is not shown if the code is already another
    const sentCode = getCode();
    try {
        const response = await fetch("run", {
            method: "POST",
            headers: { "Content-Type": "application/json" },
            body: JSON.stringify({
                code: sentCode,
                input: input.value,
                mode: document.querySelector("input[name=mode]:checked").value
            })
        });
        if (response.status === 422) {
            throw new Error("The code or the input is too long");
        }
        if (!response.ok) {
            throw new Error(`The server has a problem (${response.status})`);
        }
        const result = await response.json();
        output.textContent = result.output;
        status.textContent = getStatus(result);
        if (sentCode === getCode()) {
            showError(result.error, result.row, result.column);
        } else {
            showError(result.error, null, null);
        }
    } catch (problem) {
        status.textContent = "";
        if (problem instanceof TypeError) {
            showError("The server cannot be reached", null, null);
        } else {
            showError(problem.message, null, null);
        }
    }
    runButton.disabled = false;
}

document.addEventListener("keydown", (event) => {
    if (event.key === "Enter" && (event.metaKey || event.ctrlKey)) {
        event.preventDefault();
        runCode();
    }
});

runButton.addEventListener("click", runCode);
error.addEventListener("click", () => goToPlace(errorRow, errorColumn));
onChange(() => {
    // the place of the error can be already different
    error.disabled = true;
    saveCode();
});

document.getElementById("shortcut").textContent = "Ctrl ↵";
if (navigator.platform.startsWith("Mac")) {
    document.getElementById("shortcut").textContent = "⌘ ↵";
}
setCode(loadCode());
