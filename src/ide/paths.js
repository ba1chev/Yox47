// the path of a file is like lib/shapes/circle.yox
// and the main directory is an empty text

export function getDirectory(path) {
    return path.slice(0, Math.max(path.lastIndexOf("/"), 0));
}

export function getLastPart(path) {
    return path.slice(path.lastIndexOf("/") + 1);
}

// the path can have . and .. in it
// one which goes out of the main directory still starts with ..
export function joinPath(directory, path) {
    const parts = [];
    for (const part of `${directory}/${path}`.split("/")) {
        if (part === ".." && parts.length > 0 && parts.at(-1) !== "..") {
            parts.pop();
        } else if (part !== "" && part !== ".") {
            parts.push(part);
        }
    }
    return parts.join("/");
}

// how the path is written in a file from this directory
export function getRelativePath(directory, path) {
    let common = directory;
    let back = "";
    while (common !== "" && !path.startsWith(`${common}/`)) {
        common = getDirectory(common);
        back += "../";
    }
    if (common === "") {
        return back + path;
    }
    return back + path.slice(common.length + 1);
}

// true for the directory itself too
export function isInside(path, directory) {
    return directory === "" || path === directory || path.startsWith(`${directory}/`);
}
