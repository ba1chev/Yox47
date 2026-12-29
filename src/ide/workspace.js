import { drawTabs } from "./tabs.js";
import { isCode } from "./file_types.js";
import { drawExplorer, startExplorer } from "./explorer.js";
import { getCode, getView, onChange, focusCode, setDocument } from "./editor.js";
import { readFile, readNames, writeFile, createFile, renameFile, deleteFile } from "./files.js";

const SAVED_TABS = "yox47-tabs";
// the code was kept only in the browser before there were files
const OLD_CODE = "yox47-code";
const FIRST_NAME = "main.yox";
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

// in milliseconds after the last change
const SAVE_DELAY = 400;

const problem = document.getElementById("problem");

let names = [];
// every opened file has a tab
let opened = [];
let active = null;
// the last file which was asked for, a slower answer for another one is not shown
let wantedName = "";
let drawAction = () => {};
// the saved tabs are not replaced before they are opened
let isStarted = false;

function showProblem(message) {
    problem.textContent = message;
    problem.hidden = message === "";
}

function readSaved(key) {
    try {
        return localStorage.getItem(key);
    } catch {
        return null;
    }
}

function saveTabs() {
    if (!isStarted) {
        return;
    }
    try {
        localStorage.setItem(SAVED_TABS, JSON.stringify({
            names: opened.map((file) => file.name),
            active: active?.name
        }));
    } catch {
        // the browser does not allow it, the tabs are forgotten
    }
}

function findOpened(name) {
    return opened.find((file) => file.name === name);
}

function draw() {
    document.getElementById("editor").hidden = active === null;
    document.getElementById("empty").hidden = active !== null;
    drawExplorer(names, active?.name);
    drawTabs(opened.map((file) => file.name), active?.name, {
        open: openFile,
        close: closeFile
    });
    saveTabs();
    drawAction();
}

function show(file) {
    if (active !== null) {
        active.view = getView();
    }
    active = file;
    if (file !== null) {
        setDocument(file.text, isCode(file.name), file.view);
    }
    draw();
}

// the requests for one file wait for each other, so an old text
// is never saved after a new one
function enqueue(file, action) {
    const result = file.queue.then(action);
    file.queue = result.catch(() => {});
    return result;
}

function save(file) {
    clearTimeout(file.timer);
    return enqueue(file, async () => {
        const text = file.text;
        if (text === file.savedText || !opened.includes(file)) {
            return;
        }
        try {
            await writeFile(file.name, text);
        } catch (error) {
            throw new Error(`'${file.name}' is not saved: ${error.message}`);
        }
        file.savedText = text;
        showProblem("");
    });
}

// the problem is shown and not thrown, returning false if there is one
async function attempt(action) {
    try {
        await action();
        return true;
    } catch (error) {
        showProblem(error.message);
        return false;
    }
}

export function openFile(name) {
    wantedName = name;
    return attempt(async () => {
        if (!findOpened(name)) {
            const text = await readFile(name);
            // a second click can be faster
            if (!findOpened(name)) {
                opened.push({ name, text, savedText: text, queue: Promise.resolve() });
            }
        }
        showProblem("");
        if (wantedName === name) {
            show(findOpened(name));
        } else {
            draw();
        }
    });
}

function forget(file) {
    const index = opened.indexOf(file);
    opened = opened.filter((other) => other !== file);
    if (active === file) {
        active = null;
        // the next tab takes its place
        show(opened[index] ?? opened[index - 1] ?? null);
    } else {
        draw();
    }
}

async function closeFile(name) {
    const file = findOpened(name);
    // staying open if it cannot be saved
    if (await attempt(() => save(file)) && opened.includes(file)) {
        forget(file);
    }
}

async function create(name) {
    await createFile(name);
    names = await readNames();
    await openFile(name);
    focusCode();
}

async function rename(name, newName) {
    const file = findOpened(name);
    if (file) {
        await save(file);
        await enqueue(file, async () => {
            await renameFile(name, newName);
            file.name = newName;
        });
    } else {
        await renameFile(name, newName);
    }
    names = await readNames();
    if (file && file === active) {
        // the colors depend on the extension
        show(file);
    } else {
        draw();
    }
}

async function remove(name) {
    const file = findOpened(name);
    if (file) {
        clearTimeout(file.timer);
        await enqueue(file, () => deleteFile(name));
    } else {
        await deleteFile(name);
    }
    names = await readNames();
    if (file) {
        forget(file);
    } else {
        draw();
    }
}

export function getActive() {
    return active;
}

export async function saveAll() {
    for (const file of opened) {
        await save(file);
    }
}

// a program can create files and change the opened ones
export function refresh() {
    return attempt(async () => {
        names = await readNames();
        for (const file of [...opened]) {
            if (!names.includes(file.name)) {
                continue;
            }
            const text = await enqueue(file, () => readFile(file.name));
            // what is written in the editor in the meantime is more important
            if (file.text !== file.savedText || text === file.savedText) {
                continue;
            }
            file.text = text;
            file.savedText = text;
            if (file === active) {
                setDocument(text, isCode(file.name), getView());
            }
        }
        draw();
    });
}

async function createFirstFile() {
    await createFile(FIRST_NAME);
    await writeFile(FIRST_NAME, readSaved(OLD_CODE) ?? FIRST_CODE);
    try {
        localStorage.removeItem(OLD_CODE);
    } catch {
        // there is nothing to remove
    }
    names = [FIRST_NAME];
}

async function openSavedTabs() {
    const saved = JSON.parse(readSaved(SAVED_TABS) ?? "null") ?? { names: [names[0]] };
    for (const name of saved.names) {
        if (names.includes(name)) {
            await openFile(name);
        }
    }
    if (findOpened(saved.active)) {
        await openFile(saved.active);
    }
}

// the action is called after every change of the shown file and its name
export async function startWorkspace(newDrawAction) {
    drawAction = newDrawAction;
    startExplorer({ open: openFile, create, rename, remove });
    drawAction();
    await attempt(async () => {
        names = await readNames();
        if (names.length === 0) {
            await createFirstFile();
        }
        await openSavedTabs();
        isStarted = true;
    });
    draw();
}

onChange(() => {
    const file = active;
    file.text = getCode();
    clearTimeout(file.timer);
    file.timer = setTimeout(() => attempt(() => save(file)), SAVE_DELAY);
});

window.addEventListener("beforeunload", (event) => {
    if (opened.some((file) => file.text !== file.savedText)) {
        attempt(saveAll);
        event.preventDefault();
    }
});
