module.exports = {
  use_clause: ($) =>
    prec.right(
      seq(
        'use',
        alias(choice($._identifier, $._absolute_root_name), $.namespace),
        repeat($._identifier),
      ),
    ),
  // `use .base`: an absolute name with a single segment, which the `path` regex can't match
  // because it requires a trailing dot.
  _absolute_root_name: ($) =>
    seq(alias('.', $.path), alias($.imm_wordy_id, $.regular_identifier)),
  documented_use_clause: ($) =>
    seq($.doc_block, $._layout_semicolon, $.use_clause),
};
