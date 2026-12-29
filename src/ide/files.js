// the files are kept by the server, every function sends one request

async function send(address, method, body) {
    const request = { method };
    if (body !== undefined) {
        request.headers = { "Content-Type": "application/json" };
        request.body = JSON.stringify(body);
    }

    let response = null;
    try {
        response = await fetch(address, request);
    } catch {
        throw new Error("The server cannot be reached");
    }
    if (response.status === 422) {
        throw new Error("The text is too long");
    }
    if (!response.ok) {
        // the server explains only the problems with the files
        const problem = await response.json().catch(() => ({}));
        throw new Error(problem.detail ?? `The server has a problem (${response.status})`);
    }
    return response.json();
}

function getAddress(name) {
    return `files/${name.split("/").map(encodeURIComponent).join("/")}`;
}

// files and directories, all of them with their whole paths
export function readNames() {
    return send("files", "GET");
}

export async function readFile(name) {
    return (await send(getAddress(name), "GET")).text;
}

export function createFile(name) {
    return send("files", "POST", { name });
}

export function createDirectory(name) {
    return send("directories", "POST", { name });
}

export function writeFile(name, text) {
    return send(getAddress(name), "PUT", { text });
}

// this one and the next one work for directories too
export function renameFile(name, newName) {
    return send(getAddress(name), "PATCH", { name: newName });
}

export function deleteFile(name) {
    return send(getAddress(name), "DELETE");
}

export function runFile(name, input, mode) {
    return send("run", "POST", { name, input, mode });
}
