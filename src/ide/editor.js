import { complete } from "./completion.js";
import { TEMPLATES, isTemplatePlace } from "./templates.js";
import { escape, isInText, highlightRow } from "./highlight.js";
import { openList, closeList, getChosen, moveChosen, placeList, isListOpen, getChosenId } from
    "./suggestion_list.js";

const TAB = "    ";
const MAX_UNDO_ROWS = 200;
const PAIRS = new Map([["{", "}"], ["(", ")"], ["[", "]"], ["\"", "\""], ["'", "'"]]);

const editor = document.getElementById("editor");
const numbers = document.getElementById("numbers");
const colors = document.getElementById("colors");
// another one for every shown file, so undo never brings back the text of the last file
let code = document.getElementById("code");
// only the code has colors and templates
let isCode = true;

// zero if there is no error
let errorRow = 0;

// both keep how many symbols are left until the end of the code
// because this does not change while something is written before them

// the symbols which were closed automatically
const closers = new Set();
// the places of the last template which are not visited yet
let places = [];

// what the suggestions need from the other files, given by the page
let sources = { name: "", names: [], getText: () => "" };
// what is replaced by the chosen suggestion
let completion = null;
// where the last suggestions were searched, -1 if they are not needed any more
let searchedCaret = -1;

function getRowClass(row) {
    if (row === errorRow) {
        return "row wrong";
    }
    return "row";
}

function drawRow(row) {
    if (isCode) {
        return highlightRow(row);
    }
    return escape(row);
}

function drawCode() {
    const rows = code.value.split("\n");
    colors.innerHTML = rows.map((row, index) =>
        `<span class="${getRowClass(index + 1)}">${drawRow(row)}</span>`).join("");
    numbers.innerHTML = rows.map((row, index) =>
        `<div class="${getRowClass(index + 1)}">${index + 1}</div>`).join("");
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

function select(start, end) {
    code.setSelectionRange(start, end);
    showCaret();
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
    code.dispatchEvent(new Event("input", { bubbles: true }));
}

function isSelected() {
    return code.selectionStart !== code.selectionEnd;
}

function getRowStart(position) {
    return code.value.lastIndexOf("\n", position - 1) + 1;
}

// the part of the row before the caret
function getRowBefore() {
    return code.value.slice(getRowStart(code.selectionStart), code.selectionStart);
}

function getRowAfter() {
    return code.value.slice(code.selectionEnd).split("\n", 1)[0];
}

// adding or removing one tab in front of all selected rows
function moveRows(isBack) {
    const start = getRowStart(code.selectionStart);
    const end = code.selectionEnd;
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

// returning false if there are no more places after the caret
function goToNextPlace() {
    const length = code.value.length;
    const place = places.shift();
    if (!place || length - place.start < code.selectionEnd) {
        places = [];
        return false;
    }
    select(length - place.start, length - place.end);
    return true;
}

// the word before the caret if a template can be written in its place
function findTemplateWord() {
    const match = getRowBefore().match(/^(.*?)(\w+)$/);
    if (!isCode || !match || isSelected() || getRowAfter().trim() !== "") {
        return "";
    }
    const [, before, word] = match;
    if (TEMPLATES.has(word) && isTemplatePlace(before, word)) {
        return word;
    }
    return "";
}

// the word can be only partly written
function insertTemplate(word, start) {
    const spaces = getRowBefore().match(/^ */)[0];
    const parts = TEMPLATES.get(word).replaceAll("\n", "\n" + spaces).split(/[«»]/);
    code.setSelectionRange(start, code.selectionStart);
    insert(parts.join(""));

    // every second part is between « and »
    places = [];
    let left = code.value.length - start;
    parts.forEach((part, index) => {
        if (index % 2 === 1) {
            places.push({ start: left, end: left - part.length });
        }
        left -= part.length;
    });
    code.setSelectionRange(start, start);
    goToNextPlace();
}

function handleTab(event) {
    event.preventDefault();
    const word = findTemplateWord();
    if (!event.shiftKey && word !== "") {
        insertTemplate(word, code.selectionStart - word.length);
        return;
    }
    if (!event.shiftKey && goToNextPlace()) {
        return;
    }
    const selected = code.value.slice(code.selectionStart, code.selectionEnd);
    if (event.shiftKey || selected.includes("\n")) {
        moveRows(event.shiftKey);
    } else {
        insert(TAB);
    }
}

// the new row starts under the old one
function handleEnter(event) {
    const row = getRowBefore();
    const spaces = row.match(/^ */)[0];
    event.preventDefault();

    if (!row.trimEnd().endsWith("{")) {
        insert("\n" + spaces);
        return;
    }
    if (code.value[code.selectionEnd] !== "}") {
        insert("\n" + spaces + TAB);
        return;
    }
    // {} becomes three rows and the caret is in the middle one
    insert("\n" + spaces + TAB + "\n" + spaces);
    const caret = code.selectionStart - spaces.length - 1;
    select(caret, caret);
}

function isBeforeCloser() {
    return !isSelected() && closers.has(code.value.length - code.selectionStart);
}

// {} is deleted together if nothing is written in it
function handleBackspace(event) {
    const caret = code.selectionStart;
    if (isBeforeCloser() && PAIRS.get(code.value[caret - 1]) === code.value[caret]) {
        event.preventDefault();
        code.setSelectionRange(caret - 1, caret + 1);
        document.execCommand("delete");
    }
}

// } goes one tab back if it is the first symbol of the row
function handleBrace(event) {
    const row = getRowBefore();
    if (!isSelected() && row.endsWith(TAB) && row.trim() === "") {
        event.preventDefault();
        code.setSelectionRange(code.selectionStart - TAB.length, code.selectionStart);
        insert("}");
    }
}

function handlePair(event) {
    const opener = event.key;
    const closer = PAIRS.get(opener);
    const start = code.selectionStart;
    const selected = code.value.slice(start, code.selectionEnd);
    if (selected !== "") {
        event.preventDefault();
        insert(opener + selected + closer);
        select(start + 1, start + 1 + selected.length);
        return;
    }

    const row = getRowBefore();
    const isQuote = opener === closer;
    if (isInText(row + getRowAfter(), row.length) ||
        !/^(?:[\s)\]};,]|$)/.test(getRowAfter()) ||
        (isQuote && /\w$/.test(row))) {
        return;
    }
    event.preventDefault();
    insert(opener + closer);
    select(start + 1, start + 1);
    closers.add(code.value.length - code.selectionStart);
}

function handleSymbol(event) {
    if (isBeforeCloser() && code.value[code.selectionStart] === event.key) {
        // going over the symbol which is already there
        event.preventDefault();
        closers.delete(code.value.length - code.selectionStart);
        select(code.selectionStart + 1, code.selectionStart + 1);
    } else if (event.key === "}") {
        handleBrace(event);
    } else if (PAIRS.has(event.key)) {
        handlePair(event);
    }
}

function handleEscape() {
    if (places.length > 0) {
        places = [];
    } else {
        // the way out of the editor without a mouse
        document.getElementById("run").focus();
    }
}

// where the caret is on the screen
function getCaretPlace() {
    const before = getRowBefore();
    const rowIndex = code.value.slice(0, code.selectionStart).split("\n").length - 1;
    const row = colors.children[rowIndex];
    const { top, bottom, left } = row.getBoundingClientRect();
    if (before === "") {
        return { top, bottom, left };
    }
    // the symbol before the caret is in one of the colored parts
    const parts = document.createTreeWalker(row, NodeFilter.SHOW_TEXT);
    let length = before.length;
    let part = parts.nextNode();
    while (part.length < length) {
        length -= part.length;
        part = parts.nextNode();
    }
    const range = document.createRange();
    range.setStart(part, length - 1);
    range.setEnd(part, length);
    return { top, bottom, left: range.getBoundingClientRect().right };
}

function hideSuggestions() {
    completion = null;
    searchedCaret = -1;
    closeList();
    code.removeAttribute("aria-activedescendant");
}

// isAsked means that the list was opened with the keyboard
function showSuggestions(isAsked) {
    hideSuggestions();
    if (!isCode || isSelected() || document.activeElement !== code) {
        return;
    }
    const caret = code.selectionStart;
    searchedCaret = caret;
    const found = complete(code.value, caret, sources, isAsked);
    if (found.suggestions.length > 0) {
        completion = { ...found, caret };
        openList(found.suggestions, found.word, getCaretPlace(), acceptSuggestion);
        code.setAttribute("aria-activedescendant", getChosenId());
    }
}

function acceptSuggestion(suggestion) {
    const { start, end } = completion;
    hideSuggestions();
    if (suggestion.kind === "template") {
        insertTemplate(suggestion.name, start);
        return;
    }
    code.setSelectionRange(start, end);
    if (suggestion.kind !== "function" || code.value[end] === "(") {
        insert(suggestion.text);
        return;
    }
    insert(suggestion.text + "()");
    if (suggestion.hasParameters) {
        // the arguments are written between the brackets
        select(code.selectionStart - 1, code.selectionStart - 1);
        closers.add(code.value.length - code.selectionStart);
    }
}

// returning true if the key was for the list and not for the code
function handleListKey(event) {
    switch (event.key) {
        case "ArrowDown": {
            moveChosen(1);
            break;
        }
        case "ArrowUp": {
            moveChosen(-1);
            break;
        }
        case "Escape": {
            hideSuggestions();
            return true;
        }
        case "Enter":
        case "Tab": {
            // the whole word is already written, so only Tab can add its template
            const suggestion = getChosen();
            const isWritten = suggestion.text === completion.word &&
                (event.key === "Enter" || suggestion.kind !== "template");
            if (event.shiftKey || isWritten) {
                hideSuggestions();
                return false;
            }
            acceptSuggestion(suggestion);
            return true;
        }
        default: {
            return false;
        }
    }
    code.setAttribute("aria-activedescendant", getChosenId());
    return true;
}

function isSuggestionsKey(event) {
    return (event.ctrlKey && event.code === "Space") || (event.altKey && event.key === "Escape");
}

function handleKey(event) {
    if (isSuggestionsKey(event)) {
        event.preventDefault();
        showSuggestions(true);
        return;
    }
    // some keyboards write { with Alt or with AltGr
    const isAltGr = event.getModifierState("AltGraph");
    if (event.isComposing || event.metaKey || (event.ctrlKey && !isAltGr)) {
        return;
    }
    if (event.key.length === 1) {
        handleSymbol(event);
        return;
    }
    if (event.altKey) {
        return;
    }
    if (isListOpen() && handleListKey(event)) {
        event.preventDefault();
        return;
    }
    switch (event.key) {
        case "Tab": {
            handleTab(event);
            break;
        }
        case "Enter": {
            handleEnter(event);
            break;
        }
        case "Backspace": {
            handleBackspace(event);
            break;
        }
        case "Escape": {
            handleEscape();
            break;
        }
    }
}

// something before the caret was changed, so the kept places are not right
function forgetOldPlaces() {
    const length = code.value.length;
    for (const left of closers) {
        const symbol = code.value[length - left];
        if (length - left < code.selectionStart || ![...PAIRS.values()].includes(symbol)) {
            closers.delete(left);
        }
    }
    if (places.length > 0 && length - places[0].start < code.selectionStart) {
        places = [];
    }
}

export function getCode() {
    return code.value;
}

// what is selected and which part of the file is visible
export function getView() {
    return {
        start: code.selectionStart,
        end: code.selectionEnd,
        top: editor.scrollTop,
        left: editor.scrollLeft
    };
}

// a file which was not shown before has no view
export function setDocument(text, isNewCode, view = { start: 0, end: 0, top: 0, left: 0 }) {
    const isFocused = document.activeElement === code;
    hideSuggestions();
    const newCode = code.cloneNode(false);
    newCode.value = text;
    code.replaceWith(newCode);
    code = newCode;
    isCode = isNewCode;
    errorRow = 0;
    closers.clear();
    places = [];
    drawCode();
    editor.hidden = false;
    if (isFocused) {
        code.focus({ preventScroll: true });
    }
    code.setSelectionRange(view.start, view.end);
    editor.scrollTo(view.left, view.top);
}

// the same sources as in completion.js
export function setSources(newSources) {
    sources = newSources;
}

// after another file is read, because it can have the missing names
export function refreshSuggestions() {
    if (completion === null && code.selectionStart === searchedCaret) {
        showSuggestions(false);
    }
}

export function focusCode() {
    code.focus();
}

// zero hides the last error
export function showErrorRow(row) {
    errorRow = row;
    drawCode();
}

export function goToPlace(row, column) {
    const rows = code.value.split("\n");
    let position = column - 1;
    for (let i = 0; i < row - 1; i++) {
        position += rows[i].length + 1;
    }
    code.focus();
    select(position, position);
}

export function onChange(action) {
    editor.addEventListener("input", action);
}

// not on the text area, because it is not always the same one
editor.addEventListener("keydown", handleKey);
editor.addEventListener("input", (event) => {
    // the error is about the old code
    errorRow = 0;
    forgetOldPlaces();
    drawCode();
    // deleting only makes an open list longer
    // undo and pasting do not need a list
    if (event.inputType === "insertText" || isListOpen()) {
        // after the key is handled, because it can move the caret too
        queueMicrotask(() => showSuggestions(false));
    }
});
editor.addEventListener("focusout", hideSuggestions);
editor.addEventListener("scroll", () => {
    if (!isListOpen()) {
        return;
    }
    const place = getCaretPlace();
    const { top, bottom } = editor.getBoundingClientRect();
    if (place.top < top || place.bottom > bottom) {
        hideSuggestions();
    } else {
        placeList(place);
    }
});
window.addEventListener("resize", hideSuggestions);
document.addEventListener("selectionchange", () => {
    if (completion !== null && (isSelected() || code.selectionStart !== completion.caret)) {
        hideSuggestions();
    }
});
