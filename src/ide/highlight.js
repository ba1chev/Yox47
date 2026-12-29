// the same words as in src/lang/lexer/LexerKeywords.h
export const KEYWORDS = {
    type: ["int_t", "size_t", "float_t", "char_t", "bool_t", "void_t", "arr_t", "struct_t",
        "istream_t", "ostream_t", "ifstream_t", "ofstream_t"],
    control: ["if", "else", "switch", "case", "default", "for", "while",
        "break", "continue", "return"],
    declaration: ["import", "var", "const", "func_t"],
    other: ["true", "false", "open", "sizeof"]
};

const GROUPS = new Map();
for (const [group, words] of Object.entries(KEYWORDS)) {
    for (const word of words) {
        GROUPS.set(word, group);
    }
}

// a text which is not closed ends together with the row, as in the lexer
export const TOKENS = new RegExp([
    /(?<comment>\/\/.*)/,
    /(?<text>"(?:\\.|[^"\\\n])*"?|'(?:\\.|[^'\\\n])'?)/,
    /(?<number>\b\d+(?:\.\d+)?)/,
    /(?<word>[A-Za-z_]\w*)/
].map((part) => part.source).join("|"), "g");

const CLOSED_TEXT = /^(?:"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])')$/;

export function escape(text) {
    return text.replaceAll("&", "&amp;").replaceAll("<", "&lt;").replaceAll(">", "&gt;");
}

function getGroup(match, row) {
    const { comment, text, number, word } = match.groups;
    if (comment !== undefined) {
        return "comment";
    }
    if (text !== undefined) {
        return "text";
    }
    if (number !== undefined) {
        return "number";
    }
    if (GROUPS.has(word)) {
        return GROUPS.get(word);
    }
    // the name of a structure is a type too
    if (/\bstruct_t\s+$/.test(row.slice(0, match.index))) {
        return "type";
    }
    if (/^\s*\(/.test(row.slice(match.index + word.length))) {
        return "function";
    }
    return "";
}

// one row of code as HTML
// no token can continue on the next row
export function highlightRow(row) {
    let html = "";
    let end = 0;
    for (const match of row.matchAll(TOKENS)) {
        const group = getGroup(match, row);
        html += escape(row.slice(end, match.index));
        if (group === "") {
            html += escape(match[0]);
        } else {
            html += `<span class="${group}">${escape(match[0])}</span>`;
        }
        end = match.index + match[0].length;
    }
    return html + escape(row.slice(end));
}

// true if the next symbol will be a part of a text or of a comment
export function isInText(row, column) {
    for (const match of row.matchAll(TOKENS)) {
        const { comment, text } = match.groups;
        const end = match.index + match[0].length;
        if (match.index >= column) {
            return false;
        }
        if (comment !== undefined) {
            return true;
        }
        if (text !== undefined && (column < end || (column === end && !CLOSED_TEXT.test(text)))) {
            return true;
        }
    }
    return false;
}
