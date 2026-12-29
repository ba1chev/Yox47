import { drawTabs } from "./tabs.js";
import { isCode } from "./file_types.js";
import { isInside } from "./paths.js";
import { readSymbols } from "./symbols.js";
import { getImportedPaths } from "./completion.js";
import { drawExplorer, startExplorer } from "./explorer.js";
import { getCode, getView, onChange, focusCode, setSources, setDocument, refreshSuggestions } from
    "./editor.js";
import { readFile, readNames, writeFile, createFile, renameFile, deleteFile, createDirectory } from
    "./files.js";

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

// all files and directories with their whole paths
let names = { files: [], directories: [] };
// every opened file has a tab
let opened = [];
let active = null;
// the last file which was asked for, a slower answer for another one is not shown
let wantedName = "";
let drawAction = () => {};
// the saved tabs are not replaced before they are opened
let isStarted = false;
// the imported files which are not opened, needed only for the suggestions
let importedTexts = new Map();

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

// empty until the server answers
function getText(name) {
    const file = findOpened(name);
    if (file) {
        return file.text;
    }
    if (!names.files.includes(name)) {
        return "";
    }
    if (!importedTexts.has(name)) {
        // a slow answer does not go in the next map
        const texts = importedTexts;
        texts.set(name, "");
        readFile(name).then((text) => {
            texts.set(name, text);
            loadImports(name, text);
            refreshSuggestions();
        }).catch(() => {
            // only the suggestions from this file are missing
        });
    }
    return importedTexts.get(name);
}

// before the first suggestion is needed
function loadImports(name, text) {
    getImportedPaths(name, readSymbols(text)).forEach(getText);
}

// after every change of the files
function updateSources() {
    importedTexts = new Map();
    setSources({ name: active?.name ?? "", names: names.files, getText });
    if (active !== null && isCode(active.name)) {
        loadImports(active.name, active.text);
    }
}

function draw() {
    updateSources();
    document.getElementById("editor").hidden = active === null;
    document.getElementById("empty").hidden = active !== null;
    drawExplorer(names, active?.name ?? "");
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
// is never saved after a new one or with the old name
function enqueue(files, action) {
    const result = Promise.all(files.map((file) => file.queue)).then(action);
    for (const file of files) {
        file.queue = result.catch(() => {});
    }
    return result;
}

function save(file) {
    clearTimeout(file.timer);
    return enqueue([file], async () => {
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

function forget(files) {
    const isLeft = (file) => !files.includes(file);
    const index = opened.indexOf(active);
    // the next tab takes the place of the active one
    const next = opened.slice(index).find(isLeft) ?? opened.slice(0, index).findLast(isLeft);
    opened = opened.filter(isLeft);
    if (files.includes(active)) {
        active = null;
        show(next ?? null);
    } else {
        draw();
    }
}

async function closeFile(name) {
    const file = findOpened(name);
    // staying open if it cannot be saved
    if (await attempt(() => save(file)) && opened.includes(file)) {
        forget([file]);
    }
}

async function createEmptyDirectory(name) {
    await createDirectory(name);
    names = await readNames();
    draw();
}

async function create(name) {
    await createFile(name);
    names = await readNames();
    await openFile(name);
    focusCode();
}

// the opened files with this path or in this directory
function findOpenedInside(name) {
    return opened.filter((file) => isInside(file.name, name));
}

async function rename(name, newName) {
    const files = findOpenedInside(name);
    await Promise.all(files.map(save));
    await enqueue(files, async () => {
        await renameFile(name, newName);
        for (const file of files) {
            file.name = newName + file.name.slice(name.length);
        }
    });
    names = await readNames();
    if (files.includes(active)) {
        // the colors depend on the extension
        show(active);
    } else {
        draw();
    }
}

async function remove(name) {
    const files = findOpenedInside(name);
    files.forEach((file) => clearTimeout(file.timer));
    await enqueue(files, () => deleteFile(name));
    names = await readNames();
    forget(files);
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
            if (!names.files.includes(file.name)) {
                continue;
            }
            const text = await enqueue([file], () => readFile(file.name));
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
    names = await readNames();
}

async function openSavedTabs() {
    const saved = JSON.parse(readSaved(SAVED_TABS) ?? "null") ?? { names: [names.files[0]] };
    for (const name of saved.names) {
        if (names.files.includes(name)) {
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
    startExplorer({
        open: openFile,
        create,
        createDirectory: createEmptyDirectory,
        rename,
        remove
    });
    drawAction();
    await attempt(async () => {
        names = await readNames();
        if (names.files.length === 0) {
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
    file.timer = setTimeout(() => {
        attempt(() => save(file));
        if (isCode(file.name)) {
            // there can be a new import
            loadImports(file.name, file.text);
        }
    }, SAVE_DELAY);
});

window.addEventListener("beforeunload", (event) => {
    if (opened.some((file) => file.text !== file.savedText)) {
        attempt(saveAll);
        event.preventDefault();
    }
});
