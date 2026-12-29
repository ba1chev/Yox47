import { getIcon } from "./file_types.js";
import { getLastPart, getDirectory } from "./paths.js";

const tabs = document.getElementById("tabs");
const tabTemplate = document.getElementById("tab");

function createTab(name, names, activeName, actions) {
    const tab = tabTemplate.content.cloneNode(true).firstElementChild;
    const open = tab.querySelector(".open");
    tab.querySelector("img").src = getIcon(name);
    tab.querySelector(".name").textContent = getLastPart(name);
    // the directory is shown only if there are two files with the same name
    if (names.some((other) => other !== name && getLastPart(other) === getLastPart(name))) {
        tab.querySelector(".place").textContent = getDirectory(name) || "/";
    }
    open.title = name;
    if (name === activeName) {
        open.setAttribute("aria-current", "true");
    }
    open.addEventListener("click", () => actions.open(name));

    const close = tab.querySelector(".close");
    close.setAttribute("aria-label", `Close ${name}`);
    close.addEventListener("click", () => actions.close(name));
    return tab;
}

export function drawTabs(names, activeName, actions) {
    const isFocused = tabs.contains(document.activeElement);
    tabs.replaceChildren(...names.map((name) => createTab(name, names, activeName, actions)));
    const current = tabs.querySelector("[aria-current]");
    current?.parentElement.scrollIntoView({ block: "nearest", inline: "nearest" });
    // the tabs are new, so the focus must be given back
    if (isFocused) {
        current?.focus();
    }
}
