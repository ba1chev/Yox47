// a word alone on its row becomes one of these after Tab
// the next Tab goes to the next place between « and »
export const TEMPLATES = new Map(Object.entries({
    import: `import "«file».yox";`,
    if: `if («true») {
    «»
}`,
    else: `else {
    «»
}`,
    while: `while («true») {
    «»
}`,
    for: `for (var int_t i = 0; i < «10»; i++) {
    «»
}`,
    switch: `switch («value») {
    case «1»: {
        «»
        break;
    }
    default: {
        break;
    }
}`,
    case: `case «1»: {
    «»
    break;
}`,
    default: `default: {
    «»
    break;
}`,
    func_t: `func_t «int_t» «name»(«») {
    «»
    return 0;
}`,
    struct_t: `struct_t «Name» {
    var int_t «x» = 0;
};`
}));
