import { getIcon, addExtension } from "./file_types.js";
import { isInside, joinPath, getLastPart, getDirectory } from "./paths.js";

const HIDDEN_EXPLORER = "yox47-explorer-hidden";
const OPEN_DIRECTORIES = "yox47-open-directories";

const explorer = document.getElementById("explorer");
const toggle = document.getElementById("toggle-explorer");
const list = document.getElementById("files");
const problem = document.getElementById("explorer-error");
const rowTemplate = document.getElementById("file-row");
const inputTemplate = document.getElementById("name-row");
const dialog = document.getElementById("delete-dialog");

// what happens with the files, given by the page
let actions = {};
let files = [];
let directories = [];
let activeName = "";
const openDirectories = new Set(readSaved(OPEN_DIRECTORIES) ?? []);
// where the new files are created
let chosenDirectory = "";
// the file or the directory which is moved with the mouse
let draggedName = "";

function readSaved(key) {
    try {
        return JSON.parse(localStorage.getItem(key));
    } catch {
        return null;
    }
}

function saveSetting(key, value) {
    try {
        localStorage.setItem(key, JSON.stringify(value));
    } catch {
        // the browser does not allow it, everything is as new the next time
    }
}

function showProblem(message) {
    problem.textContent = message;
    problem.hidden = message === "";
}

// the problem is shown and not thrown
async function attempt(action) {
    try {
        await action();
        showProblem("");
    } catch (error) {
        showProblem(error.message);
    }
}

function setHidden(isHidden) {
    explorer.hidden = isHidden;
    toggle.setAttribute("aria-expanded", String(!isHidden));
    saveSetting(HIDDEN_EXPLORER, isHidden);
}

function isDirectory(name) {
    return directories.includes(name);
}

// together with the directories around it
function openDirectory(name) {
    for (let directory = name; directory !== ""; directory = getDirectory(directory)) {
        openDirectories.add(directory);
    }
    saveSetting(OPEN_DIRECTORIES, [...openDirectories]);
}

function toggleDirectory(name) {
    chosenDirectory = name;
    if (openDirectories.has(name)) {
        openDirectories.delete(name);
        saveSetting(OPEN_DIRECTORIES, [...openDirectories]);
    } else {
        openDirectory(name);
    }
    drawRows();
}

function findRow(name) {
    return [...list.children].find((row) => row.dataset.name === name);
}

function focusRow(name) {
    findRow(name)?.querySelector(".open").focus();
}

function getRowIcon(name, isFolder) {
    if (isFolder) {
        return "icons/folder.svg";
    }
    return getIcon(name);
}

// every directory moves its files a little to the right
function setDepth(row, directory) {
    row.style.setProperty("--depth", directory.split("/").filter((part) => part !== "").length);
}

// a row where the name of a file or of a directory is written
// save receives the path and can throw an error, then the row stays
function createInputRow({ name, directory, isFolder }, save, close) {
    const row = inputTemplate.content.cloneNode(true).firstElementChild;
    const input = row.querySelector("input");
    const icon = row.querySelector("img");
    let isClosed = false;

    function getName() {
        const newName = input.value.trim();
        if (isFolder) {
            return newName;
        }
        return addExtension(newName);
    }

    // the focus is already somewhere else if the row was left with the mouse
    function cancel(isLeft) {
        if (!isClosed) {
            isClosed = true;
            showProblem("");
            close(isLeft);
        }
    }

    async function confirm() {
        const newName = getName();
        if (newName === "" || newName === name) {
            cancel(false);
            return;
        }
        // a second Enter must not send the same name again
        input.readOnly = true;
        try {
            await save(joinPath(directory, newName));
            isClosed = true;
            showProblem("");
        } catch (error) {
            showProblem(error.message);
            input.readOnly = false;
            input.focus();
        }
    }

    setDepth(row, directory);
    input.value = name;
    icon.src = getRowIcon(getName(), isFolder);
    input.addEventListener("input", () => {
        icon.src = getRowIcon(getName(), isFolder);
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

function startCreating(isFolder) {
    const directory = chosenDirectory;
    setHidden(false);
    openDirectory(directory);
    drawRows();
    const row = createInputRow({ name: "", directory, isFolder }, async (path) => {
        if (isFolder) {
            await actions.createDirectory(path);
            chosenDirectory = path;
            openDirectory(path);
            drawRows();
            focusRow(path);
        } else {
            await actions.create(path);
        }
    }, () => row.remove());
    // under the name of its directory
    if (directory === "") {
        list.prepend(row);
    } else {
        findRow(directory).after(row);
    }
    row.querySelector("input").focus();
}

// the open directories keep their state under the new name
async function move(name, newName) {
    await actions.rename(name, newName);
    for (const directory of [...openDirectories]) {
        if (isInside(directory, name)) {
            openDirectories.delete(directory);
            openDirectories.add(newName + directory.slice(name.length));
        }
    }
    chosenDirectory = getDirectory(newName);
    openDirectory(chosenDirectory);
    drawRows();
    focusRow(newName);
}

function startRenaming(name) {
    const oldRow = findRow(name);
    const lastPart = getLastPart(name);
    const row = createInputRow({
        name: lastPart,
        directory: getDirectory(name),
        isFolder: isDirectory(name)
    }, (newName) => move(name, newName), (isLeft) => {
        row.replaceWith(oldRow);
        if (!isLeft) {
            focusRow(name);
        }
    });
    oldRow.replaceWith(row);
    const input = row.querySelector("input");
    input.focus();
    if (isDirectory(name)) {
        input.select();
    } else {
        // the extension usually stays the same
        input.setSelectionRange(0, lastPart.replace(/\.[^.]*$/, "").length);
    }
}

function getDeletedCount(name) {
    const count = files.filter((file) => isInside(file, name)).length;
    if (!isDirectory(name) || count === 0) {
        return "";
    }
    if (count === 1) {
        return " and the file in it";
    }
    return ` and all ${count} files in it`;
}

function startDeleting(name) {
    document.getElementById("delete-name").textContent = name;
    document.getElementById("delete-count").textContent = getDeletedCount(name);
    dialog.returnValue = "";
    dialog.showModal();
    dialog.onclose = () => {
        if (dialog.returnValue !== "delete") {
            focusRow(name);
            return;
        }
        attempt(() => actions.remove(name));
    };
}

function choose(name) {
    if (isDirectory(name)) {
        toggleDirectory(name);
    } else {
        chosenDirectory = getDirectory(name);
        actions.open(name);
    }
}

function createRow(name) {
    const row = rowTemplate.content.cloneNode(true).firstElementChild;
    const open = row.querySelector(".open");
    row.dataset.name = name;
    setDepth(row, getDirectory(name));
    row.querySelector("img").src = getRowIcon(name, isDirectory(name));
    row.querySelector(".name").textContent = getLastPart(name);
    if (isDirectory(name)) {
        row.classList.add("directory");
        row.classList.toggle("chosen", name === chosenDirectory);
        open.setAttribute("aria-expanded", String(openDirectories.has(name)));
    }
    if (name === activeName) {
        open.setAttribute("aria-current", "true");
    }
    open.title = name;
    open.addEventListener("click", () => choose(name));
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

// the directories are before the files
function getVisibleNames(directory) {
    const isHere = (name) => getDirectory(name) === directory;
    const visible = [];
    for (const name of directories.filter(isHere)) {
        visible.push(name);
        if (openDirectories.has(name)) {
            visible.push(...getVisibleNames(name));
        }
    }
    return [...visible, ...files.filter(isHere)];
}

function drawRows() {
    const focusedName = document.activeElement.closest("#files li")?.dataset.name;
    list.replaceChildren(...getVisibleNames("").map(createRow));
    // the rows are new, so the focus must be given back
    if (focusedName !== undefined) {
        focusRow(focusedName);
    }
}

export function drawExplorer(names, newActiveName) {
    ({ files, directories } = names);
    // the opened file is always visible
    if (newActiveName !== activeName) {
        activeName = newActiveName;
        chosenDirectory = getDirectory(activeName);
        openDirectory(chosenDirectory);
    }
    if (!isDirectory(chosenDirectory)) {
        chosenDirectory = "";
    }
    drawRows();
}

export function startExplorer(newActions) {
    actions = newActions;
    setHidden(readSaved(HIDDEN_EXPLORER) === true);
}

// where the dragged file goes, null if it cannot be moved there
function getDropDirectory(event) {
    let directory = event.target.closest("li")?.dataset.name ?? "";
    if (!isDirectory(directory)) {
        directory = getDirectory(directory);
    }
    if (draggedName === "" || directory === getDirectory(draggedName) ||
        isInside(directory, draggedName)) {
        return null;
    }
    return directory;
}

function clearDropPlace() {
    list.classList.remove("drop");
    list.querySelector(".drop")?.classList.remove("drop");
}

list.addEventListener("dragstart", (event) => {
    draggedName = event.target.closest("li")?.dataset.name ?? "";
    event.dataTransfer.effectAllowed = "move";
    event.dataTransfer.setData("text/plain", draggedName);
});
list.addEventListener("dragover", (event) => {
    const directory = getDropDirectory(event);
    clearDropPlace();
    if (directory === null) {
        return;
    }
    event.preventDefault();
    if (directory === "") {
        list.classList.add("drop");
    } else {
        findRow(directory).classList.add("drop");
    }
});
list.addEventListener("dragleave", clearDropPlace);
list.addEventListener("drop", (event) => {
    const directory = getDropDirectory(event);
    const name = draggedName;
    event.preventDefault();
    clearDropPlace();
    if (directory !== null) {
        attempt(() => move(name, joinPath(directory, getLastPart(name))));
    }
});
list.addEventListener("dragend", () => {
    draggedName = "";
    clearDropPlace();
});
// the empty place under the files is the main directory
list.addEventListener("click", (event) => {
    if (event.target === list) {
        chosenDirectory = "";
        drawRows();
    }
});

toggle.addEventListener("click", () => setHidden(!explorer.hidden));
document.getElementById("new-file").addEventListener("click", () => startCreating(false));
document.getElementById("new-directory").addEventListener("click", () => startCreating(true));
document.getElementById("first-file").addEventListener("click", () => startCreating(false));
document.addEventListener("keydown", (event) => {
    if ((event.metaKey || event.ctrlKey) && !event.shiftKey && !event.altKey &&
        event.code === "KeyB") {
        event.preventDefault();
        setHidden(!explorer.hidden);
    }
});
