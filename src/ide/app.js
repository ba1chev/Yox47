import { highlightRow } from "./highlight.js";

const TAB = "    ";
const MAX_UNDO_ROWS = 200;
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

const editor = document.getElementById("editor");
const numbers = document.getElementById("numbers");
const colors = document.getElementById("colors");
const code = document.getElementById("code");
const input = document.getElementById("input");
const runButton = document.getElementById("run");
const output = document.getElementById("output");
const error = document.getElementById("error");
const status = document.getElementById("status");

// the place of the last error, the row is zero if there is no error
let errorRow = 0;
let errorColumn = 0;

function getRowClass(row) {
    if (row === errorRow) {
        return "row wrong";
    }
    return "row";
}

function drawCode() {
    const rows = code.value.split("\n");
    colors.innerHTML = rows.map((row, index) =>
        `<span class="${getRowClass(index + 1)}">${highlightRow(row)}</span>`).join("");
    numbers.innerHTML = rows.map((row, index) =>
        `<div class="${getRowClass(index + 1)}">${index + 1}</div>`).join("");
}

function saveCode() {
    try {
        localStorage.setItem(SAVED_CODE, code.value);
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

// the browser moves the page only when it handles the key itself
function showCaret() {
    const rowHeight = colors.firstElementChild.offsetHeight;
    const rowsBefore = code.value.slice(0, code.selectionStart).split("\n").length - 1;
    const top = rowsBefore * rowHeight;
    // one more row is left visible on both sides
    const bottom = top + 3 * rowHeight;
    if (top < editor.scrollTop) {
        editor.scrollTop = top;
    } else if (bottom > editor.scrollTop + editor.clientHeight) {
        editor.scrollTop = bottom - editor.clientHeight;
    }
}

// not changing the value directly, because then undo does not work
// but this is too slow for many rows
function insert(text) {
    if (text.split("\n").length <= MAX_UNDO_ROWS) {
        document.execCommand("insertText", false, text);
        showCaret();
        return;
    }
    code.setRangeText(text);
    code.dispatchEvent(new Event("input"));
}

function getRowStart(position) {
    return code.value.lastIndexOf("\n", position - 1) + 1;
}

// adding or removing one tab in front of all selected rows
function moveRows(isBack) {
    const start = getRowStart(code.selectionStart);
    const end = Math.max(code.selectionEnd, start);
    const oldText = code.value.slice(start, end);
    let newText = oldText.replace(/^/gm, TAB);
    if (isBack) {
        newText = oldText.replace(/^ {1,4}/gm, "");
    }
    if (newText === oldText) {
        return;
    }
    code.setSelectionRange(start, end);
    if (newText === "") {
        document.execCommand("delete");
    } else {
        insert(newText);
    }
    code.setSelectionRange(start, start + newText.length);
}

function handleTab(event) {
    const selected = code.value.slice(code.selectionStart, code.selectionEnd);
    event.preventDefault();
    if (event.shiftKey || selected.includes("\n")) {
        moveRows(event.shiftKey);
    } else {
        insert(TAB);
    }
}

// the new row starts under the old one
function handleEnter(event) {
    const row = code.value.slice(getRowStart(code.selectionStart), code.selectionStart);
    let spaces = row.match(/^ */)[0];
    if (row.trimEnd().endsWith("{")) {
        spaces += TAB;
    }
    event.preventDefault();
    insert("\n" + spaces);
}

// } goes one tab back if it is the first symbol of the row
function handleBrace(event) {
    const start = code.selectionStart;
    const row = code.value.slice(getRowStart(start), start);
    if (start === code.selectionEnd && row.endsWith(TAB) && row.trim() === "") {
        event.preventDefault();
        code.setSelectionRange(start - TAB.length, start);
        insert("}");
    }
}

function goToError() {
    const rows = code.value.split("\n");
    let position = errorColumn - 1;
    for (let i = 0; i < errorRow - 1; i++) {
        position += rows[i].length + 1;
    }
    code.focus();
    code.setSelectionRange(position, position);
    const rowHeight = colors.firstElementChild.offsetHeight;
    editor.scrollTop = Math.max(0, errorRow * rowHeight - editor.clientHeight / 2);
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
    drawCode();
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
    const sentCode = code.value;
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
        if (sentCode === code.value) {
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

code.addEventListener("input", () => {
    // the error is about the old code
    errorRow = 0;
    error.disabled = true;
    drawCode();
    saveCode();
});

code.addEventListener("keydown", (event) => {
    if (event.isComposing || event.metaKey || event.ctrlKey || event.altKey) {
        return;
    }
    if (event.key === "Tab") {
        handleTab(event);
    } else if (event.key === "Enter") {
        handleEnter(event);
    } else if (event.key === "}") {
        handleBrace(event);
    } else if (event.key === "Escape") {
        // the way out of the editor without a mouse
        runButton.focus();
    }
});

document.addEventListener("keydown", (event) => {
    if (event.key === "Enter" && (event.metaKey || event.ctrlKey)) {
        event.preventDefault();
        runCode();
    }
});

runButton.addEventListener("click", runCode);
error.addEventListener("click", goToError);

document.getElementById("shortcut").textContent = "Ctrl ↵";
if (navigator.platform.startsWith("Mac")) {
    document.getElementById("shortcut").textContent = "⌘ ↵";
}
code.value = loadCode();
drawCode();
