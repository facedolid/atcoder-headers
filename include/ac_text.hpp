#pragma once
// Library: https://github.com/facedolid/atcoder-headers

#include "ac.hpp"

namespace ac_detail::text {

constexpr char map_char(char c, std::string_view from, std::string_view to) {
    if (from.size() != to.size())
        throw invalid_argument("map_char: from and to must have the same size");
    const size_t index = from.find(c);
    if (index == std::string_view::npos)
        throw invalid_argument("map_char: character is not in from");
    return to[index];
}

inline vi prefix_function(string_view s) {
    vi result(s.size());
    for (int i = 1; i < sz(s); ++i) {
        int j = result[i - 1];
        while (j > 0 && s[i] != s[j]) j = result[j - 1];
        if (s[i] == s[j]) ++j;
        result[i] = j;
    }
    return result;
}

inline vi z_function(string_view s) {
    int n = sz(s);
    vi result(n);
    if (n == 0) return result;
    result[0] = n;
    int left = 0, right = 0;
    for (int i = 1; i < n; ++i) {
        if (i < right) result[i] = min(right - i, result[i - left]);
        while (i + result[i] < n && s[result[i]] == s[i + result[i]])
            ++result[i];
        if (i + result[i] > right) {
            left = i;
            right = i + result[i];
        }
    }
    return result;
}

inline vi kmp_search(string_view text, string_view pattern) {
    if (pattern.empty()) return {};
    vi prefix = prefix_function(pattern), result;
    int matched = 0;
    for (int i = 0; i < sz(text); ++i) {
        while (matched > 0 && text[i] != pattern[matched])
            matched = prefix[matched - 1];
        if (text[i] == pattern[matched]) ++matched;
        if (matched == sz(pattern)) {
            result.push_back(i - sz(pattern) + 1);
            matched = prefix[matched - 1];
        }
    }
    return result;
}

}  // namespace ac_detail::text

// @acf fn Trie — () -> Trie — 文字列の挿入・完全一致・接頭辞個数を扱うTrie

/// 文字列の登録個数と接頭辞で始まる語の個数を管理する。
///
/// 戻り値: 空のTrie。insertで1個登録、eraseは1個削除し不在ならfalse。contains/countは完全一致、prefix_count/starts_withは接頭辞一致の個数/有無。emptyは登録0個かを返します。空文字と重複を扱います。
///
/// 注意: insert/erase/clearは内部状態を変更。全char値のバイト列に対応し、大小文字・NUL・上位ビットも区別します。操作はO(|s| log Σ)、Σは最大256。空文字の操作とsize/emptyはO(1)。ノード数と個数はintに収まること。eraseはノードを解放せず、clearで空の1ノードに戻します。
///
/// 呼び分け: メンバはstring_viewを受け取り入力文字列を保存しません。NULを含む語は長さ付きstring_viewかstringで渡します。UTF-8はバイト列として扱います。prefix_count("")はsize()、starts_with("")は!empty()です。
class Trie {
    friend class CheckedTrie;
    struct Node {
        map<char, int> next;
        int pass = 0;
        int terminal = 0;
    };

    vector<Node> nodes_{1};
    int words_ = 0;

    /// 文字列が対応する状態を探し、なければ `-1` を返す。
    int node_for(string_view s) const {
        int v = 0;
        for (char c : s) {
            auto it = nodes_[v].next.find(c);
            if (it == nodes_[v].next.end()) return -1;
            v = it->second;
        }
        return v;
    }

public:
    /// 空のTrieを構築する。
    Trie() = default;

    /// 登録語をすべて削除して空のTrieに戻す。
    void clear() {
        nodes_.assign(1, Node{});
        words_ = 0;
    }

    /// 文字列 `s` を1個登録する。
    void insert(string_view s) {
        int v = 0;
        ++nodes_[v].pass;
        for (char c : s) {
            auto [it, inserted] = nodes_[v].next.emplace(c, sz(nodes_));
            int next = it->second;
            if (inserted) nodes_.emplace_back();
            v = next;
            ++nodes_[v].pass;
        }
        ++nodes_[v].terminal;
        ++words_;
    }

    /// 文字列 `s` を1個削除し、存在しなければ `false` を返す。
    bool erase(string_view s) {
        int v = node_for(s);
        if (v < 0 || nodes_[v].terminal == 0) return false;
        v = 0;
        --nodes_[v].pass;
        for (char c : s) {
            v = nodes_[v].next.at(c);
            --nodes_[v].pass;
        }
        --nodes_[v].terminal;
        --words_;
        return true;
    }

    /// 文字列 `s` が1個以上登録されているか判定する。
    bool contains(string_view s) const {
        int v = node_for(s);
        return v >= 0 && nodes_[v].terminal > 0;
    }

    /// 文字列 `s` の登録個数を返す。
    int count(string_view s) const {
        int v = node_for(s);
        return v < 0 ? 0 : nodes_[v].terminal;
    }

    /// `prefix` で始まる登録語の個数を返す。
    int prefix_count(string_view prefix) const {
        int v = node_for(prefix);
        return v < 0 ? 0 : nodes_[v].pass;
    }

    /// prefixで始まる登録語があるか判定する。空prefixは登録語があればtrue。
    bool starts_with(string_view prefix) const { return prefix_count(prefix) > 0; }

    /// 登録語がないか判定する。
    bool empty() const { return words_ == 0; }

    /// 重複と空文字を含む登録語の総数を返す。
    int size() const { return words_; }
};

class CheckedTrie {
    Trie trie_;

public:
    void insert(string_view word) {
        constexpr auto limit = static_cast<size_t>(numeric_limits<int>::max());
        if (trie_.words_ == numeric_limits<int>::max())
            throw overflow_error("trie: word count exceeds int range");
        auto& nodes = trie_.nodes_;
        int state = 0;
        size_t prefix = 0;
        for (; prefix < word.size(); ++prefix) {
            const auto edge = nodes[state].next.find(word[prefix]);
            if (edge == nodes[state].next.end()) break;
            state = edge->second;
        }
        const auto missing = word.size() - prefix;
        if (missing > limit - nodes.size())
            throw length_error("trie: node count exceeds int range");
        if (missing != 0) {
            const auto first = nodes.size();
            vector<Trie::Node> suffix(missing);
            for (size_t index = 1; index < missing; ++index)
                suffix[index - 1].next.emplace(word[prefix + index], static_cast<int>(first + index));
            if (first + missing > nodes.capacity())
                nodes.reserve(max(first + missing, min(limit, nodes.capacity() * 2)));
            nodes[state].next.emplace(word[prefix], static_cast<int>(first));
            for (auto& node : suffix) nodes.push_back(std::move(node));
        }
        state = 0;
        ++nodes[state].pass;
        for (char byte : word) {
            state = nodes[state].next.at(byte);
            ++nodes[state].pass;
        }
        ++nodes[state].terminal;
        ++trie_.words_;
    }

    bool erase(string_view word) { return trie_.erase(word); }
    void clear() { trie_.clear(); }
    bool contains(string_view word) const { return trie_.contains(word); }
    int count(string_view word) const { return trie_.count(word); }
    int prefix_count(string_view prefix) const { return trie_.prefix_count(prefix); }
    bool starts_with(string_view prefix) const { return trie_.starts_with(prefix); }
    bool empty() const { return trie_.empty(); }
    int size() const { return trie_.size(); }
};

// @acf fn AhoCorasick — (string alphabet="abcdefghijklmnopqrstuvwxyz") -> AhoCorasick — 複数パターンの失敗リンク付き文字列オートマトン

/// 複数のパターンを登録し、文章内の出現をまとめて照合する。
///
/// 引数 `alphabet`: 空でなく、重複のないバイト文字の列。省略時は `"abcdefghijklmnopqrstuvwxyz"`。
///
/// 戻り値: 未構築のAhoCorasick。add(pattern)で登録順のIDを得て、build()後にmatch_counts(text)でIDごとの出現数を取得。重複・重なりも数えます。登録0件なら空結果。
///
/// 注意: add/buildは内部を更新。buildは再実行可。状態数をS、alphabet長をAとすると構築時間/メモリO(SA)。照合は文章長と出力数に比例。各個数と状態IDがintに収まること。
///
/// 呼び分け: addはbuild前かつ非空のパターン。範囲外文字、空/重複alphabet、build後のaddはinvalid_argument。構築前の照合や不正状態はassert。
class AhoCorasick {
    friend class CheckedAhoCorasick;
    struct Node {
        vector<int> next;
        vi terminal_ids;
        int failure = 0;
        int output_link = 0;
        int output_count = 0;

        /// 指定したアルファベット数の空状態を構築する。
        explicit Node(int alphabet_size) : next(alphabet_size, -1) {}
    };

    int alphabet_size_;
    array<int, 256> code_{};
    vector<Node> nodes_;
    vector<int> pattern_nodes_;
    bool built_ = false;

    /// 構築済みであることを確認する内部処理。
    void require_built() const { assert(built_); }

    /// 文字をアルファベットの添字へ変換する内部処理。
    int code(char c) const {
        return code_[static_cast<unsigned char>(c)];
    }

    /// 状態番号が有効であることを確認する内部処理。
    int checked_state(int state) const {
        assert(0 <= state && state < static_cast<int>(nodes_.size()));
        return state;
    }

public:
    /// 指定したアルファベットで空のオートマトンを構築する。
    explicit AhoCorasick(string alphabet = "abcdefghijklmnopqrstuvwxyz")
        : alphabet_size_(static_cast<int>(alphabet.size())) {
        if (alphabet.empty())
            throw invalid_argument("AhoCorasick: alphabet must not be empty");
        code_.fill(-1);
        for (int i = 0; i < alphabet_size_; ++i) {
            const unsigned char c = static_cast<unsigned char>(alphabet[i]);
            if (code_[c] != -1)
                throw invalid_argument("AhoCorasick: alphabet has duplicate characters");
            code_[c] = i;
        }
        nodes_.emplace_back(alphabet_size_);
    }

    /// パターンを登録し、登録順のパターンIDを返す。
    int add(string_view pattern) {
        if (built_)
            throw invalid_argument("AhoCorasick: add must precede build");
        if (pattern.empty())
            throw invalid_argument("AhoCorasick: empty patterns are not supported");
        for (char c : pattern)
            if (code(c) < 0)
                throw invalid_argument("AhoCorasick: pattern has a character outside alphabet");

        int state = 0;
        for (char c : pattern) {
            const int index = code(c);
            if (nodes_[state].next[index] == -1) {
                nodes_[state].next[index] = static_cast<int>(nodes_.size());
                nodes_.emplace_back(alphabet_size_);
            }
            state = nodes_[state].next[index];
        }
        const int pattern_id = static_cast<int>(pattern_nodes_.size());
        pattern_nodes_.push_back(state);
        nodes_[state].terminal_ids.push_back(pattern_id);
        return pattern_id;
    }

    /// BFS順に失敗リンクと未接続文字の遷移を構築する。
    void build() {
        if (built_) return;
        queue<int> pending;
        build_pending(pending);
    }

private:
    template<class Pending>
    void build_pending(Pending& pending) {
        for (int c = 0; c < alphabet_size_; ++c) {
            int child = nodes_[0].next[c];
            if (child == -1) {
                nodes_[0].next[c] = 0;
            } else {
                nodes_[child].failure = 0;
                pending.push(child);
            }
        }
        while (!pending.empty()) {
            const int state = pending.front();
            pending.pop();
            const int failure = nodes_[state].failure;
            nodes_[state].output_link =
                !nodes_[failure].terminal_ids.empty()
                    ? failure
                    : nodes_[failure].output_link;
            nodes_[state].output_count =
                static_cast<int>(nodes_[state].terminal_ids.size()) +
                nodes_[failure].output_count;
            for (int c = 0; c < alphabet_size_; ++c) {
                int child = nodes_[state].next[c];
                if (child == -1) {
                    nodes_[state].next[c] = nodes_[failure].next[c];
                } else {
                    nodes_[child].failure = nodes_[failure].next[c];
                    pending.push(child);
                }
            }
        }
        built_ = true;
    }

public:
    /// オートマトンの状態数を返す。
    int size() const { return static_cast<int>(nodes_.size()); }

    /// 登録済みパターン数を返す。
    int pattern_count() const {
        return static_cast<int>(pattern_nodes_.size());
    }

    /// 状態 `state` から文字 `c` を読んだ遷移先を返す。
    int step(int state, char c) const {
        require_built();
        checked_state(state);
        const int index = code(c);
        if (index < 0)
            throw invalid_argument("AhoCorasick: text has a character outside alphabet");
        return nodes_[state].next[index];
    }

    /// 状態 `state` の失敗リンク先を返す。
    int failure_link(int state) const {
        require_built();
        return nodes_[checked_state(state)].failure;
    }

    /// failure chain上で最も近い出力状態を返す。
    int output_link(int state) const {
        require_built();
        return nodes_[checked_state(state)].output_link;
    }

    /// 状態 `state` で終わる登録パターンIDの一覧を返す。
    const vi& terminal_ids(int state) const {
        require_built();
        return nodes_[checked_state(state)].terminal_ids;
    }

    /// 状態 `state` を末尾とするパターン総数を返す。
    int output_count(int state) const {
        require_built();
        return nodes_[checked_state(state)].output_count;
    }

    /// `text` 中の各登録パターンの出現回数を返す。
    vi match_counts(string_view text) const {
        require_built();
        vi result(pattern_count(), 0);
        int state = 0;
        for (char c : text) {
            state = step(state, c);
            for (int output = state; output != 0;
                 output = nodes_[output].output_link) {
                for (int pattern_id : nodes_[output].terminal_ids)
                    ++result[pattern_id];
            }
        }
        return result;
    }
};

class CheckedAhoCorasick {
    AhoCorasick automaton_;
    static constexpr auto limit_ = static_cast<size_t>(numeric_limits<int>::max());

    struct Pending {
        vector<int> states;
        size_t read = 0;
        bool empty() const { return read == states.size(); }
        int front() const { return states[read]; }
        void pop() { ++read; }
        void push(int state) { states.push_back(state); }
    };

    template<class T>
    static void reserve_for(vector<T>& values, size_t required) {
        if (required > values.capacity())
            values.reserve(std::max(required, std::min(limit_, values.capacity() * 2)));
    }

    static string checked_alphabet(string alphabet) {
        if (alphabet.size() > 256) throw invalid_argument("aho_corasick: alphabet exceeds 256 bytes");
        return alphabet;
    }

    void require_built() const {
        if (!automaton_.built_) throw invalid_argument("aho_corasick: build must precede queries");
    }

    template<class I> requires numeric_limits<I>::is_integer
    int checked_state(I state) const {
        require_built();
        if (state < 0 || state >= size()) throw out_of_range("aho_corasick: invalid state");
        return static_cast<int>(state);
    }

public:
    explicit CheckedAhoCorasick(string alphabet = "abcdefghijklmnopqrstuvwxyz")
        : automaton_(checked_alphabet(std::move(alphabet))) {}

    int add(string_view pattern) {
        if (automaton_.built_) throw invalid_argument("aho_corasick: add must precede build");
        if (pattern.empty()) throw invalid_argument("aho_corasick: empty pattern");
        auto& nodes = automaton_.nodes_;
        auto& patterns = automaton_.pattern_nodes_;
        if (patterns.size() == limit_) throw length_error("aho_corasick: too many patterns");
        for (char byte : pattern)
            if (automaton_.code(byte) < 0)
                throw invalid_argument("aho_corasick: pattern has a character outside alphabet");
        int state = 0;
        size_t prefix = 0;
        for (; prefix < pattern.size(); ++prefix) {
            const int next = nodes[state].next[automaton_.code(pattern[prefix])];
            if (next < 0) break;
            state = next;
        }
        const auto missing = pattern.size() - prefix;
        if (missing > limit_ - nodes.size()) throw length_error("aho_corasick: too many states");
        const int id = static_cast<int>(patterns.size());
        reserve_for(patterns, patterns.size() + 1);
        if (missing == 0) {
            nodes[state].terminal_ids.push_back(id);
        } else {
            const auto first = nodes.size();
            vector<AhoCorasick::Node> suffix;
            suffix.reserve(missing);
            for (size_t index = 0; index < missing; ++index) {
                auto& node = suffix.emplace_back(automaton_.alphabet_size_);
                if (index + 1 < missing)
                    node.next[automaton_.code(pattern[prefix + index + 1])] = static_cast<int>(first + index + 1);
            }
            suffix.back().terminal_ids.push_back(id);
            reserve_for(nodes, first + missing);
            nodes[state].next[automaton_.code(pattern[prefix])] = static_cast<int>(first);
            for (auto& node : suffix) nodes.push_back(std::move(node));
            state = static_cast<int>(nodes.size() - 1);
        }
        patterns.push_back(state);
        return id;
    }

    void build() {
        if (automaton_.built_) return;
        Pending pending;
        pending.states.reserve(automaton_.nodes_.size());
        automaton_.build_pending(pending);
    }

    int size() const { return automaton_.size(); }
    int pattern_count() const { return automaton_.pattern_count(); }
    int step(auto state, char byte) const { return automaton_.step(checked_state(state), byte); }
    int failure_link(auto state) const { return automaton_.failure_link(checked_state(state)); }
    int output_link(auto state) const { return automaton_.output_link(checked_state(state)); }
    int output_count(auto state) const { return automaton_.output_count(checked_state(state)); }
    vi terminal_ids(auto state) const { return automaton_.terminal_ids(checked_state(state)); }

    vi match_counts(string_view text) const {
        require_built();
        if (text.size() > limit_) throw length_error("aho_corasick: text too long");
        return automaton_.match_counts(text);
    }
};
