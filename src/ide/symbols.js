import { TOKENS, KEYWORDS } from "./highlight.js";

// finds what is declared in the code, the code is usually not finished
// so everything which is not understood is skipped

const ALL_TOKENS = new RegExp(`${TOKENS.source}|(?<symbol>\\S)`, "g");
const ALL_KEYWORDS = new Set(Object.values(KEYWORDS).flat());
// a { after them starts a block and not the values of a structure
const BEFORE_BLOCK = new Set([")", "else", ":", "{", "}", ";"]);

// comments are tokens too
export function readTokens(text) {
    return [...text.matchAll(ALL_TOKENS)].map((match) => {
        const [kind] = Object.entries(match.groups).find(([, value]) => value !== undefined);
        return { kind, text: match[0], start: match.index, end: match.index + match[0].length };
    });
}

export function isName(token) {
    return token?.kind === "word" && !ALL_KEYWORDS.has(token.text);
}

// the type which starts from this token, null if there is no such
function readType(tokens, index) {
    let next = index;
    const isArray = tokens[next]?.text === "arr_t";
    if (isArray) {
        next += 1;
    }
    const word = tokens[next]?.text;
    if (word === "arr_t" || !KEYWORDS.type.includes(word)) {
        return null;
    }
    next += 1;
    let structure = "";
    if (word === "struct_t") {
        if (!isName(tokens[next])) {
            return null;
        }
        structure = tokens[next].text;
        next += 1;
    }
    const text = tokens.slice(index, next).map((token) => token.text).join(" ");
    return { text, structure, isArray, next };
}

// the token is var or const, null if the name is not written
function readVariable(tokens, index) {
    const type = readType(tokens, index + 1);
    if (type === null || !isName(tokens[type.next])) {
        return null;
    }
    // a variable cannot be used in its own value
    const end = tokens.slice(type.next).find((token) => token.text === ";");
    return {
        name: tokens[type.next].text,
        type,
        isConstant: tokens[index].text === "const",
        next: type.next,
        visibleFrom: end?.end ?? Infinity
    };
}

function readFunction(tokens, index) {
    const type = readType(tokens, index + 1);
    if (type === null || tokens[type.next]?.kind !== "word") {
        return null;
    }
    return { name: tokens[type.next].text, type, parameters: [], next: type.next };
}

// the open blocks after some of the tokens, the last one is the innermost
class Blocks {
    constructor() {
        this.reset();
    }

    // functions and structures are never inside of something else
    // so an unclosed block does not change what is after it
    reset() {
        // how many ( and [ are open
        this.depth = 0;
        this.blocks = [];
        this.open("top");
    }

    // top, structure, function, for, block or values
    // the header of a function or of a loop is a block with the names in it
    // and its body is another one
    open(kind, declared = null) {
        this.blocks.push({ kind, declared, depth: this.depth, variables: [] });
    }

    getLast() {
        return this.blocks.at(-1);
    }

    openBrace(previous) {
        const { kind, depth } = this.getLast();
        if (kind !== "values" && kind !== "structure" && this.depth === depth &&
            BEFORE_BLOCK.has(previous?.text)) {
            this.open("block");
        } else {
            this.open("values");
        }
    }

    closeBrace() {
        if (this.blocks.length === 1) {
            return;
        }
        const { kind, depth } = this.blocks.pop();
        this.depth = depth;
        if (kind === "block" && ["function", "for"].includes(this.getLast().kind)) {
            this.blocks.pop();
        }
    }

    declare(variable) {
        const { kind, declared, variables } = this.getLast();
        if (kind === "structure") {
            declared.fields.push(variable);
        } else if (kind === "function") {
            declared.parameters.push(variable);
            variables.push({ ...variable, visibleFrom: 0 });
        } else {
            variables.push(variable);
        }
    }

    // the closest ones are first and hide the others with the same name
    getVisible(position) {
        const visible = new Map();
        for (const variable of this.blocks.flatMap((block) => block.variables).reverse()) {
            if (variable.visibleFrom <= position && !visible.has(variable.name)) {
                visible.set(variable.name, variable);
            }
        }
        return [...visible.values()];
    }
}

// place describes the given position: in what kind of block it is,
// which tokens are before it and which variables can be used there
export function readSymbols(text, position = 0) {
    const tokens = readTokens(text).filter((token) => token.kind !== "comment");
    const symbols = { imports: [], structures: [], functions: [], place: null };
    const blocks = new Blocks();

    function savePlace(index) {
        symbols.place = {
            kind: blocks.getLast().kind,
            isInParens: blocks.depth > blocks.getLast().depth,
            before: tokens.slice(0, index),
            variables: blocks.getVisible(position)
        };
    }

    // the tokens before this one are already read as a part of another one
    let next = 0;
    tokens.forEach((token, index) => {
        if (symbols.place === null && token.start >= position) {
            savePlace(index);
        }
        if (index < next) {
            return;
        }
        switch (token.text) {
            case "import": {
                if (tokens[index + 1]?.kind === "text") {
                    symbols.imports.push(tokens[index + 1].text.replaceAll("\"", ""));
                }
                break;
            }
            case "struct_t": {
                if (isName(tokens[index + 1]) && tokens[index + 2]?.text === "{") {
                    const structure = {
                        name: tokens[index + 1].text,
                        fields: [],
                        start: token.start
                    };
                    symbols.structures.push(structure);
                    blocks.reset();
                    blocks.open("structure", structure);
                    next = index + 3;
                }
                break;
            }
            case "func_t": {
                const declared = readFunction(tokens, index);
                blocks.reset();
                if (declared !== null) {
                    symbols.functions.push(declared);
                    blocks.open("function", declared);
                    next = declared.next + 1;
                }
                break;
            }
            case "for": {
                blocks.open("for");
                break;
            }
            case "var":
            case "const": {
                const variable = readVariable(tokens, index);
                if (variable !== null) {
                    blocks.declare(variable);
                    next = variable.next + 1;
                }
                break;
            }
            case "(":
            case "[": {
                blocks.depth += 1;
                break;
            }
            case ")":
            case "]": {
                blocks.depth = Math.max(blocks.depth - 1, blocks.getLast().depth);
                break;
            }
            case "{": {
                blocks.openBrace(tokens[index - 1]);
                break;
            }
            case "}": {
                blocks.closeBrace();
                break;
            }
        }
    });
    if (symbols.place === null) {
        savePlace(tokens.length);
    }
    return symbols;
}
