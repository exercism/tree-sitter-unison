#define WS_CASES \
  case ' ': \
  case '\f': \
  case '\n': \
  case '\r': \
  case '\t': \
  case '\v'

#define SYMBOLIC_CASES \
    case '$': \
    case '%': \
    case '^': \
    case '&': \
    case '*': \
    case '-': \
    case '=': \
    case '+': \
    case '<': \
    case '>': \
    case '.': \
    case '~': \
    case '\\': \
    case '/': \
    case ':': \
    case '!': \
    case '|'

static bool isws(uint32_t c) {
  switch (c) {
    WS_CASES: return true;
    default: return false;
  }
}


static bool seq(const char * restrict s, State *state) {
  size_t len = strlen(s);
  for (size_t i = 0; i < len; i++) {
    int32_t c = s[i];
    int32_t c2 = PEEK;
    if (c != c2) return false;
    S_ADVANCE;
  }
  return true;
}

static bool indent_exists(State *state) { return state->indents->len != 0; };

// A layout opened by GUARD_LAYOUT_START is stored with this bit set, so the scanner can tell
// whether the innermost layout holds the guards of a case.
#define GUARD_LAYOUT_FLAG (1u << 20)

static uint32_t back_indent(State *state) {
  return VEC_BACK(state->indents) & ~GUARD_LAYOUT_FLAG;
}

static bool in_guard_layout(State *state) {
  return indent_exists(state) && (VEC_BACK(state->indents) & GUARD_LAYOUT_FLAG);
}

static bool same_indent(uint32_t indent, State *state) {
    return
        (indent == 0 && !indent_exists(state))
        || (indent_exists(state) && indent == back_indent(state));
}

static bool smaller_indent(uint32_t indent, State *state) {
  LOG(INFO, "->smaller_indent (indent = %u, indent exists = %c, col = %u, PEEK = %c, indent exists: %s)\n", indent, indent_exists(state) ? 'y' : 'n', COL, PEEK, indent_exists(state) ? "yes" : "no");
  if (indent_exists(state)) {
    LOG(VERBOSE, "indent exists and indent = %u, back = %u\n", indent, back_indent(state));
  }
  return indent_exists(state) && (indent < back_indent(state));
}

static bool indent_lesseq(uint32_t indent, State *state) {
	LOG(INFO, "indent_lesseq: indent = %u\n", indent);
	return indent_exists(state) && indent <= back_indent(state);
}

static bool after_error(State *state) { return all_syms(state->symbols); }

static bool symbolic(uint32_t c) {
  switch (c) {
    SYMBOLIC_CASES:
      return true;
    default:
      return false;
  }
}
