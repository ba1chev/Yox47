import { KEYWORDS } from "./highlight.js";
import { isCode } from "./file_types.js";
import { joinPath, getDirectory, getRelativePath } from "./paths.js";
import { TEMPLATES, isTemplatePlace } from "./templates.js";
import { isName, readTokens, readSymbols } from "./symbols.js";

// decides what can be written at the caret

const SIMPLE_TYPES = KEYWORDS.type.filter((word) => !["void_t", "arr_t", "struct_t"].includes(word));
// an array and a result of a function cannot be streams
const VALUE_TYPES = SIMPLE_TYPES.filter((word) => !word.includes("stream"));
// they are followed by a type
const BEFORE_TYPE = ["var", "const", "func_t", "arr_t"];
const BEFORE_STATEMENT = ["{", "}", ";", ":", "else"];
// the shortest text which is searched in the middle of a name
const MIN_MIDDLE_LENGTH = 2;

function createWord(word, kind = "keyword") {
    return { name: word, label: word, text: word, kind, detail: "" };
}

function createVariable(variable, kind = "variable") {
    let detail = variable.type.text;
    if (variable.isConstant) {
        detail = `const ${detail}`;
    }
    return { ...createWord(variable.name, kind), detail };
}

function createFunction({ name, type, parameters }) {
    const list = parameters.map((parameter) =>
        `${createVariable(parameter).detail} ${parameter.name}`).join(", ");
    return {
        ...createWord(name, "function"),
        detail: `(${list}) ${type.text}`,
        hasParameters: parameters.length > 0
    };
}

// found by the name of the structure, but struct_t is written too
function createStructType({ name }) {
    return { ...createWord(name, "structure"), label: `struct_t ${name}`, text: `struct_t ${name}` };
}

function createTypes(words, structures) {
    return [
        ...words.map((word) => createWord(word, "type")),
        ...structures.map(createStructType),
        createWord("struct_t", "type")
    ];
}

// a name in an import is relative to the file where it is written
export function getImportedPaths(name, symbols) {
    return symbols.imports.map((imported) => joinPath(getDirectory(name), imported));
}

// everything which can be used in the file, together with the imported files
function readProgram(symbols, position, { name, getText }) {
    // a structure must be above the place where it is used
    const structures = symbols.structures.filter((structure) => structure.start < position);
    const functions = [...symbols.functions];
    const known = new Set();
    const waiting = getImportedPaths(name, symbols);
    while (waiting.length > 0) {
        const path = waiting.pop();
        if (path !== name && !known.has(path)) {
            known.add(path);
            const imported = readSymbols(getText(path));
            structures.push(...imported.structures);
            functions.push(...imported.functions);
            waiting.push(...getImportedPaths(path, imported));
        }
    }
    return { structures, functions };
}

// the index of the bracket which is closed by this one
function findOpener(tokens, index) {
    let depth = 0;
    for (let i = index; i >= 0; i--) {
        if (tokens[i].text === ")" || tokens[i].text === "]") {
            depth += 1;
        } else if (tokens[i].text === "(" || tokens[i].text === "[") {
            depth -= 1;
        }
        if (depth === 0) {
            return i;
        }
    }
    return -1;
}

// the structure before the point which is the last token
// for example a.b[i]. or f(x).
function findStructure(tokens, variables, program) {
    let index = tokens.length - 2;
    let closer = "";
    if (tokens[index]?.text === ")" || tokens[index]?.text === "]") {
        closer = tokens[index].text;
        index = findOpener(tokens, index) - 1;
    }
    const token = tokens[index];
    if (!isName(token)) {
        return null;
    }

    let type = null;
    if (tokens[index - 1]?.text === ".") {
        const outer = findStructure(tokens.slice(0, index), variables, program);
        type = outer?.fields.find((field) => field.name === token.text)?.type;
    } else if (closer === ")") {
        type = program.functions.find((declared) => declared.name === token.text)?.type;
    } else {
        type = variables.find((variable) => variable.name === token.text)?.type;
    }
    // an array has no fields, only its elements have
    if (!type || type.isArray !== (closer === "]")) {
        return null;
    }
    return program.structures.find((structure) => structure.name === type.structure) ?? null;
}

function getTypeSuggestions(previous, place, program) {
    if (previous === "arr_t") {
        return createTypes(VALUE_TYPES, program.structures);
    }
    if (previous === "func_t") {
        return createTypes([...VALUE_TYPES, "void_t"], program.structures);
    }
    if (place.kind === "structure") {
        return createTypes([...VALUE_TYPES, "arr_t"], program.structures);
    }
    return createTypes([...SIMPLE_TYPES, "arr_t"], program.structures);
}

// the start of a function, of a structure or of a statement
function getStartSuggestions(place, program) {
    if (place.kind === "top") {
        // the imports are before everything else
        if (place.before.every((token) => !["func_t", "struct_t"].includes(token.text))) {
            return ["import", "struct_t", "func_t"].map((word) => createWord(word));
        }
        return ["struct_t", "func_t"].map((word) => createWord(word));
    }
    if (place.kind === "structure") {
        return ["var", "const"].map((word) => createWord(word));
    }
    return [
        ...place.variables.map((variable) => createVariable(variable)),
        ...program.functions.map(createFunction),
        ...["var", "const", ...KEYWORDS.control].map((word) => createWord(word))
    ];
}

function getValueSuggestions(previous, place, program) {
    const suggestions = [
        ...place.variables.map((variable) => createVariable(variable)),
        // a function without a result has no value
        ...program.functions.filter((declared) => declared.type.text !== "void_t")
            .map(createFunction),
        ...["true", "false", "sizeof"].map((word) => createWord(word))
    ];
    if (previous === "=") {
        suggestions.push(createWord("open"));
    }
    if (previous === "(") {
        // a cast or sizeof
        suggestions.push(...createTypes(VALUE_TYPES, program.structures));
    }
    return suggestions;
}

function getWordSuggestions(place, program) {
    const tokens = place.before;
    const last = tokens.at(-1);
    const previous = last?.text;
    const beforePrevious = tokens.at(-2)?.text;

    if (previous === ".") {
        const structure = findStructure(tokens, place.variables, program);
        return (structure?.fields ?? []).map((field) => createVariable(field, "field"));
    }
    if (previous === "struct_t") {
        // without a word before it this is the name of a new structure
        if (![...BEFORE_TYPE, "("].includes(beforePrevious)) {
            return [];
        }
        return program.structures.map(({ name }) => createWord(name, "structure"));
    }
    if (BEFORE_TYPE.includes(previous)) {
        return getTypeSuggestions(previous, place, program);
    }
    if (KEYWORDS.type.includes(previous) || isName(last) ||
        ["number", "text"].includes(last?.kind) || previous === "]") {
        // a new name or an operator
        return [];
    }
    if (place.kind === "function") {
        if (previous === "(" || previous === ",") {
            return ["var", "const"].map((word) => createWord(word));
        }
        return [];
    }
    if (place.kind === "for" && previous === "(" && beforePrevious === "for") {
        return [createWord("var"), ...place.variables.map((variable) => createVariable(variable))];
    }
    if (place.kind === "top" ||
        (["structure", "block"].includes(place.kind) && !place.isInParens &&
        BEFORE_STATEMENT.includes(previous))) {
        return getStartSuggestions(place, program);
    }
    return getValueSuggestions(previous, place, program);
}

// the names of the files in import "..." and in open("...")
function getFileSuggestions(before, { name, names }) {
    const paths = names.filter((other) => other !== name)
        .map((other) => getRelativePath(getDirectory(name), other));
    if (/\bimport\s+"[^"]*$/.test(before)) {
        return paths.filter(isCode).map((path) => createWord(path, "file"));
    }
    if (/\bopen\s*\(\s*"[^"]*$/.test(before)) {
        return paths.filter((path) => !isCode(path)).map((path) => createWord(path, "file"));
    }
    return [];
}

// smaller is better, -1 if the name is not suitable
function getRank({ name, kind }, word) {
    if (name.startsWith(word)) {
        return 0;
    }
    if (name.toLowerCase().startsWith(word.toLowerCase())) {
        return 1;
    }
    // only the names from the program, the words of the language are known
    if (!["keyword", "type"].includes(kind) && word.length >= MIN_MIDDLE_LENGTH &&
        name.toLowerCase().includes(word.toLowerCase())) {
        return 2;
    }
    return -1;
}

function choose(suggestions, word) {
    return suggestions
        .map((suggestion) => ({ ...suggestion, rank: getRank(suggestion, word) }))
        .filter((suggestion) => suggestion.rank !== -1)
        .sort((left, right) => left.rank - right.rank);
}

// the sources have the name of the opened file, the names of all files
// and getText, which returns the code of one of them
// start and end show which part of the text is replaced
// isAsked means that the list was opened with the keyboard
export function complete(text, caret, sources, isAsked) {
    const rowStart = text.lastIndexOf("\n", caret - 1) + 1;
    const rowBefore = text.slice(rowStart, caret);
    const rowAfter = text.slice(caret).split("\n", 1)[0];
    const nothing = { start: caret, end: caret, word: "", suggestions: [] };

    const lastToken = readTokens(rowBefore).at(-1);
    if (lastToken?.kind === "comment") {
        return nothing;
    }
    if (lastToken?.kind === "text" && !/^(["']).*\1$/.test(lastToken.text)) {
        const word = lastToken.text.slice(1);
        return {
            start: caret - word.length,
            // the old name is replaced to its end
            end: caret + rowAfter.match(/^[^"]*/)[0].length,
            word,
            suggestions: choose(getFileSuggestions(rowBefore, sources), word)
        };
    }

    const word = rowBefore.match(/\w*$/)[0];
    const start = caret - word.length;
    if (/^\d/.test(word) || (!isAsked && /^\w/.test(rowAfter))) {
        return nothing;
    }
    const symbols = readSymbols(text, start);
    const { place } = symbols;
    // nothing is written yet, but there are only a few possible words
    if (word === "" && !isAsked && ![".", "struct_t", ...BEFORE_TYPE].includes(place.before.at(-1)?.text)) {
        return nothing;
    }

    // main cannot be called in a useful way
    const program = readProgram(symbols, start, sources);
    program.functions = program.functions.filter((declared) => declared.name !== "main");
    const suggestions = choose(getWordSuggestions(place, program), word);
    for (const suggestion of suggestions) {
        if (suggestion.kind === "keyword" && TEMPLATES.has(suggestion.name) &&
            rowAfter.trim() === "" &&
            isTemplatePlace(rowBefore.slice(0, rowBefore.length - word.length), suggestion.name)) {
            suggestion.kind = "template";
            suggestion.detail = "Tab";
        }
    }
    // there is nothing to add to the word
    if (suggestions.length === 1 && suggestions[0].text === word &&
        suggestions[0].kind !== "template") {
        return nothing;
    }
    return { start, end: caret, word, suggestions };
}
