#pragma once
#include "llama.h"
#include <string>
#include <vector>

namespace fumeto::plamo {

// Parse PFML3 marks only in the template. Text from the page can itself
// contain strings that look like control tokens.
inline bool append(const llama_vocab * vocab, std::vector<llama_token> & out,
                   const std::string & part, bool marks) {
    if (part.empty()) return true;
    const auto start = out.size();
    out.resize(start + part.size() + 8);
    const int n = llama_tokenize(vocab, part.data(), part.size(), out.data() + start,
                                 out.size() - start, false, marks);
    if (n <= 0) return false;
    out.resize(start + n);
    return true;
}

inline bool prompt(const llama_vocab * vocab, const std::string & text, const std::string & target,
                   const std::string & page, std::vector<llama_token> & out) {
    if (target != "en" && target != "es" && target != "fr" &&
        target != "de" && target != "it" && target != "id") return false;
    const auto bos = llama_vocab_bos(vocab);
    if (bos == LLAMA_TOKEN_NULL) return false;
    out.assign(1, bos);
    const std::string tag = "<|plamo:tag|>", msg = "<|plamo:msg|>";
    const std::string lang = "<|plamo:key|>lang<|plamo:val|>";
    return append(vocab, out, tag + "dataset" + msg + "translation", true)
        && (page.empty() || (append(vocab, out, tag + "context" + msg, true)
                          && append(vocab, out, page, false)))
        && append(vocab, out, tag + "input" + lang + "ja" + msg, true)
        && append(vocab, out, text, false)
        && append(vocab, out, tag + "output" + lang + target + msg, true);
}
}
