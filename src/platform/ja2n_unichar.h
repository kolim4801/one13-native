// ja2n_unichar - H-14 (BACKLOG D-040d/e): Unicode character gates for native text input.
// Own code of the JA2 native port (not upstream SFI-SCLA code).
//
// Pipeline: SDL_TEXTINPUT (UTF-8, composed by the OS keyboard layout) -> WM_CHAR UTF-16
// code units (sdl_win.cpp) -> folded into the KEY_DOWN/KEY_REPEAT atom of the same key
// press and marked KEYSTATE_UNICODE_CHAR (input.cpp FoldCharIntoLastKeyDown) -> the name
// and text-field gates below decide whether the character may enter the string.
// Headless proof: tests/unit/unichar_test.cpp spies decoded text-input events through
// these gates (the visual IMP acceptance on a RUSSIAN build stays VM-gated).
#pragma once

namespace ja2n {

// May `cp` (a composed character) enter a text field? Rejects C0/C1 controls, DEL,
// surrogates (UTF-16 halves of astral characters), standalone combining marks,
// zero-width/bidi marks and the U+nFFFE non-characters.
bool unichar_valid(unsigned cp);

// IMP begin-screen name gate ("IMP Begin Screen.cpp"): the original ASCII rule verbatim
// for plain VK events, plus composed Unicode characters for folded atoms. `unicode_composed`
// mirrors KEYSTATE_UNICODE_CHAR (input.h): without it a >=0x80 value is a raw VK code and
// stays rejected, exactly like the pre-H-14 behavior.
bool name_char_allowed(unsigned key, bool unicode_composed);

// Generic text-field gate ("Text Input.cpp"): a composed non-ASCII character (folded atom)
// enters fields that accept letters (INPUTTYPE_ALPHA). ASCII keeps its VK paths in the
// original code, so this helper never decides ASCII.
bool field_char_allowed(unsigned key, bool alpha_field, bool unicode_composed);

}  // namespace ja2n
