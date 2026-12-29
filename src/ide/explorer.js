import { getIcon, addExtension } from "./file_types.js";

const HIDDEN_EXPLORER = "yox47-explorer-hidden";

const explorer = document.getElementById("explorer");
const toggle = document.getElementById("toggle-explorer");
const list = document.getElementById("files");
const problem = document.getElementById("explorer-error");
const rowTemplate = document.getElementById("file-row");
const inputTemplate = document.getElementById("name-row");
const dialog = document.getElementById("delete-dialog");

// what happens with the files, given by the page
let actions = {};

function showProblem(message) {
    problem.textContent = message;
    problem.hidden = message === "";
}

function setHidden(isHidden) {
    explorer.hidden = isHidden;
    toggle.setAttribute("aria-expanded", String(!isHidden));
    try {
        localStorage.setItem(HIDDEN_EXPLORER, String(isHidden));
    } catch {
        // the browser does not allow it, the panel is shown the next time
    }
}

function wasHidden() {
    try {
        return localStorage.getItem(HIDDEN_EXPLORER) === "true";
    } catch {
        return false;
    }
}

function findRow(name) {
    return [...list.children].find((row) => row.dataset.name === name);
}

function focusFile(name) {
    findRow(name)?.querySelector(".open").focus();
}

// a row where the name of a file is written
// save receives the name and can throw an error, then the row stays
function createInputRow(name, save, close) {
    const row = inputTemplate.content.cloneNode(true).firstElementChild;
    const input = row.querySelector("input");
    const icon = row.querySelector("img");
    let isClosed = false;

    // the focus is already somewhere else if the row was left with the mouse
    function cancel(isLeft) {
        if (!isClosed) {
            isClosed = true;
            showProblem("");
            close(isLeft);
        }
    }

    async function confirm() {
        const newName = addExtension(input.value.trim());
        if (newName === "" || newName === name) {
            cancel(false);
            return;
        }
        // a second Enter must not send the same name again
        input.readOnly = true;
        try {
            await save(newName);
            isClosed = true;
            showProblem("");
        } catch (error) {
            showProblem(error.message);
            input.readOnly = false;
            input.focus();
        }
    }

    input.value = name;
    icon.src = getIcon(addExtension(name));
    input.addEventListener("input", () => {
        icon.src = getIcon(addExtension(input.value.trim()));
    });
    input.addEventListener("blur", () => {
        if (!input.readOnly) {
            cancel(true);
        }
    });
    input.addEventListener("keydown", (event) => {
        if (event.key === "Enter" && !event.isComposing && !input.readOnly) {
            confirm();
        } else if (event.key === "Escape") {
            cancel(false);
        }
    });
    return row;
}

function startCreating() {
    setHidden(false);
    const row = createInputRow("", actions.create, () => row.remove());
    list.prepend(row);
    row.querySelector("input").focus();
}

function startRenaming(name) {
    const oldRow = findRow(name);
    const row = createInputRow(name, async (newName) => {
        await actions.rename(name, newName);
        focusFile(newName);
    }, (isLeft) => {
        row.replaceWith(oldRow);
        if (!isLeft) {
            focusFile(name);
        }
    });
    oldRow.replaceWith(row);
    // the extension usually stays the same
    const input = row.querySelector("input");
    input.focus();
    input.setSelectionRange(0, name.replace(/\.[^.]*$/, "").length);
}

function startDeleting(name) {
    document.getElementById("delete-name").textContent = name;
    dialog.returnValue = "";
    dialog.showModal();
    dialog.onclose = async () => {
        if (dialog.returnValue !== "delete") {
            focusFile(name);
            return;
        }
        try {
            await actions.remove(name);
            showProblem("");
        } catch (error) {
            showProblem(error.message);
        }
    };
}

function createRow(name, activeName) {
    const row = rowTemplate.content.cloneNode(true).firstElementChild;
    const open = row.querySelector(".open");
    row.dataset.name = name;
    row.querySelector("img").src = getIcon(name);
    row.querySelector(".name").textContent = name;
    if (name === activeName) {
        open.setAttribute("aria-current", "true");
    }
    open.title = name;
    open.addEventListener("click", () => actions.open(name));
    open.addEventListener("keydown", (event) => {
        if (event.key === "F2") {
            startRenaming(name);
        } else if (event.key === "Delete") {
            startDeleting(name);
        }
    });

    const rename = row.querySelector(".rename");
    rename.setAttribute("aria-label", `Rename ${name}`);
    rename.addEventListener("click", () => startRenaming(name));
    const remove = row.querySelector(".delete");
    remove.setAttribute("aria-label", `Delete ${name}`);
    remove.addEventListener("click", () => startDeleting(name));
    return row;
}

export function drawExplorer(names, activeName) {
    const focusedName = document.activeElement.closest("#files li")?.dataset.name;
    list.replaceChildren(...names.map((name) => createRow(name, activeName)));
    // the rows are new, so the focus must be given back
    if (focusedName !== undefined) {
        focusFile(focusedName);
    }
}

export function startExplorer(newActions) {
    actions = newActions;
    setHidden(wasHidden());
}

toggle.addEventListener("click", () => setHidden(!explorer.hidden));
document.getElementById("new-file").addEventListener("click", startCreating);
document.getElementById("first-file").addEventListener("click", startCreating);
document.addEventListener("keydown", (event) => {
    if ((event.metaKey || event.ctrlKey) && !event.shiftKey && !event.altKey &&
        event.code === "KeyB") {
        event.preventDefault();
        setHidden(!explorer.hidden);
    }
});
