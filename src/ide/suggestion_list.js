// the list under the caret

// the letter in front of every suggestion
const SIGNS = {
    variable: "x",
    field: "•",
    function: "ƒ",
    structure: "S",
    type: "T",
    keyword: "k",
    template: "≡",
    file: "F"
};
// in pixels
const GAP = 4;

const list = document.getElementById("suggestions");
const rowTemplate = document.getElementById("suggestion");

let suggestions = [];
let chosen = 0;

function drawChosen() {
    [...list.children].forEach((row, index) => {
        row.setAttribute("aria-selected", String(index === chosen));
    });
    list.children[chosen].scrollIntoView({ block: "nearest" });
}

// the written part of the name is brighter
function drawLabel(element, { label, name }, word) {
    // the label can have struct_t in front of the name
    const nameStart = label.length - name.length;
    const start = label.toLowerCase().indexOf(word.toLowerCase(), nameStart);
    const match = document.createElement("b");
    match.textContent = label.slice(start, start + word.length);
    element.append(label.slice(0, start), match, label.slice(start + word.length));
}

export function isListOpen() {
    return !list.hidden;
}

export function closeList() {
    list.hidden = true;
}

// under the row of the caret or above it if there is no space
export function placeList({ left, top, bottom }) {
    const { width, height } = list.getBoundingClientRect();
    let listTop = bottom + GAP;
    if (listTop + height > window.innerHeight) {
        listTop = Math.max(top - GAP - height, 0);
    }
    list.style.top = `${listTop}px`;
    list.style.left = `${Math.max(Math.min(left, window.innerWidth - width - GAP), 0)}px`;
}

export function openList(newSuggestions, word, place, accept) {
    suggestions = newSuggestions;
    chosen = 0;
    list.replaceChildren(...suggestions.map((suggestion, index) => {
        const row = rowTemplate.content.cloneNode(true).firstElementChild;
        row.id = `suggestion-${index}`;
        const sign = row.querySelector(".sign");
        sign.textContent = SIGNS[suggestion.kind];
        sign.classList.add(`sign-${suggestion.kind}`);
        drawLabel(row.querySelector(".label"), suggestion, word);
        row.querySelector(".detail").textContent = suggestion.detail;
        row.addEventListener("click", () => accept(suggestion));
        return row;
    }));
    list.hidden = false;
    list.scrollTop = 0;
    drawChosen();
    placeList(place);
}

export function getChosen() {
    return suggestions[chosen];
}

export function getChosenId() {
    return `suggestion-${chosen}`;
}

// the first one is after the last one
export function moveChosen(step) {
    chosen = (chosen + step + suggestions.length) % suggestions.length;
    drawChosen();
}

// the code must not lose the focus
list.addEventListener("mousedown", (event) => event.preventDefault());
