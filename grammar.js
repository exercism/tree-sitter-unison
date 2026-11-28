const bindings = require("./grammar/term-");
const types = require("./grammar/types");
const useClause = require("./grammar/use-clause");
const identifiers = require("./grammar/identifier");
const reserved = require("./grammar/reserved");
const watch = require("./grammar/watch");
const externals = require("./grammar/externals");
const conflicts = require("./grammar/conflicts");

module.exports = grammar({
  name: "unison",
  precedences: ($) => [
    ["function_application", "operator"], // `myFn a b + c` is equivalent to `((myFn a) b) + c`
    ["_infix_op_application", "_prefix_function_application"],
    ["literal_function", "function_application"],
    ["constructor_or_variable_pattern", "_lhs"],
  ],
  conflicts,
  externals,
  extras: ($) => [/\\?\s/, $.comment],
  rules: {
    unison: ($) =>
      choice(
        seq(repeat($._top_item), $.namespace_pragma, repeat($._top_item)),
        repeat($._top_item),
      ),
    ...reserved,
    _top_item: ($) =>
      choice(
        // The semicolon ends a watch expression at the end of its line, when the next line starts at column 0.
        seq($.watch_expression, optional($._layout_semicolon)),
        seq($.test_watch_expression, optional($._layout_semicolon)),
        $.type_declaration,
        alias($.documented_type_declaration, $.type_declaration),
        alias($.documented_binding, $.term_declaration),
        alias($.binding, $.term_declaration),
        $.fold,
        seq($.documented_use_clause, optional($._layout_semicolon)),
        // The semicolon stops a top-level `use` from taking the names on the following lines.
        seq($.use_clause, optional($._layout_semicolon)),
        alias($.effect_declaration, $.ability_declaration),
        alias($.documented_effect_declaration, $.ability_declaration),
      ),
    namespace_pragma: ($) =>
      prec.right(
        seq(
          'namespace',
          alias($._identifier, $.namespace),
        ),
      ),
    ...bindings,
    ...types,
    ...useClause,
    ...identifiers,
    ...watch,
  },
});
