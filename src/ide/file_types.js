const EXTENSION = ".yox";

// only these files can be run
export function isCode(name) {
    return name.endsWith(EXTENSION);
}

// a name without an extension becomes code
export function addExtension(name) {
    if (name === "" || name.includes(".")) {
        return name;
    }
    return name + EXTENSION;
}

export function getIcon(name) {
    if (isCode(name)) {
        return "icons/yox.svg";
    }
    return "icons/file.svg";
}
