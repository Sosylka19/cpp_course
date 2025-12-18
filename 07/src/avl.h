#include <functional>
#include <utility>
#include <cstddef>
#include <stdexcept>

template <class Node>
class BiIterator {
public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type        = Node;
    using difference_type   = std::ptrdiff_t;
    using pointer           = Node*;
    using reference         = Node&;

    BiIterator() = default;
    BiIterator(pointer cur, pointer root) : current_(cur), root_(root) {}

    reference operator*() const { return *current_; }
    pointer operator->() const { return current_; }

    friend bool operator==(const BiIterator& a, const BiIterator& b) { return a.current_ == b.current_; }
    friend bool operator!=(const BiIterator& a, const BiIterator& b) { return !(a == b); }

    BiIterator& operator++() {
        if (!current_) return *this;

        if (current_->right) {
            current_ = current_->right;
            while (current_->left) current_ = current_->left;
            return *this;
        }

        auto p = current_->parent;
        while (p && current_ == p->right) {
            current_ = p;
            p = p->parent;
        }
        current_ = p;
        return *this;
    }

    BiIterator operator++(int) { auto tmp = *this; ++(*this); return tmp; }

    BiIterator& operator--() {
        if (!current_) {
            current_ = root_;
            if (!current_) return *this;
            while (current_->right) current_ = current_->right;
            return *this;
        }

        if (current_->left) {
            current_ = current_->left;
            while (current_->right) current_ = current_->right;
            return *this;
        }

        auto p = current_->parent;
        while (p && current_ == p->left) {
            current_ = p;
            p = p->parent;
        }
        current_ = p;
        return *this;
    }

    BiIterator operator--(int) { auto tmp = *this; --(*this); return tmp; }

private:
    pointer current_ = nullptr;
    pointer root_ = nullptr;
};

template <class Key, class T, class Compare = std::less<Key>, class Allocator = std::allocator<std::pair<const Key, T>>>
class avl {
    struct avl_node_ {
        avl_node_* left = nullptr;
        avl_node_* right = nullptr;
        avl_node_* parent = nullptr;
        std::pair<Key, T> pr;
        std::size_t height = 1;

        avl_node_(const Key& key, const T& value) : pr(key, value) {}
    };

public:
    using iterator = BiIterator<avl_node_>;
    using const_iterator = BiIterator<const avl_node_>;

    avl() = default;

    avl(const Key& key, const T& value) {
        root_ = new avl_node_(key, value);
        size_ = 1;
    }

    ~avl() {
        destroy_(root_);
        root_ = nullptr;
        size_ = 0;
    }

    T& operator[](const Key& key) noexcept {
        auto* n = find_(root_, key);
        if (n) return n->pr.second;
        insert(key, T{});
        n = find_(root_, key);
        return n->pr.second;
    }

    T& at(const Key& key) {
        auto* n = find_(root_, key);
        if (!n) throw std::out_of_range("Key not found");
        return n->pr.second;
    }

    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }

    void clear() noexcept {
        destroy_(root_);
        root_ = nullptr;
        size_ = 0;
    }

    iterator insert(const Key& key, const T& value) {
        bool inserted = false;
        root_ = insert_(root_, nullptr, key, value, inserted);
        if (inserted) ++size_;
        return iterator(find_(root_, key), root_);
    }

    void erase(const Key& key) noexcept {
        bool erased = false;
        root_ = erase_(root_, key, erased);
        if (root_) root_->parent = nullptr;
        if (erased && size_ > 0) --size_;
    }

    iterator find(const Key& key) noexcept {
        return iterator(find_(root_, key), root_);
    }

    const_iterator find(const Key& key) const noexcept {
        return const_iterator(find_(root_, key), root_);
    }

    bool contains(const Key& key) const noexcept {
        return find_(root_, key) != nullptr;
    }

    iterator begin() noexcept {
        return iterator(minValueNode_(root_), root_);
    }

    const_iterator begin() const noexcept {
        return const_iterator(minValueNode_(root_), root_);
    }

    iterator end() noexcept {
        return iterator(nullptr, root_);
    }

    const_iterator end() const noexcept {
        return const_iterator(nullptr, root_);
    }

    iterator rbegin() noexcept {
        return iterator(maxValueNode_(root_), root_);
    }

    const_iterator rbegin() const noexcept {
        return const_iterator(maxValueNode_(root_), root_);
    }

    iterator rend() noexcept {
        return iterator(nullptr, root_);
    }

    const_iterator rend() const noexcept {
        return const_iterator(nullptr, root_);
    }

private:
    static std::size_t height_(avl_node_* n) noexcept { return n ? n->height : 0; }

    static void fixheight_(avl_node_* n) noexcept {
        const std::size_t hl = height_(n->left);
        const std::size_t hr = height_(n->right);
        n->height = (hl > hr ? hl : hr) + 1;
    }

    static int bfactor_(avl_node_* n) noexcept {
        return static_cast<int>(height_(n->right)) - static_cast<int>(height_(n->left));
    }

    static avl_node_* rotateRight_(avl_node_* p) noexcept {
        avl_node_* q = p->left;
        avl_node_* qr = q->right;

        q->right = p;
        q->parent = p->parent;

        p->left = qr;
        p->parent = q;
        if (qr) qr->parent = p;

        if (q->parent) {
            if (q->parent->left == p) q->parent->left = q;
            else if (q->parent->right == p) q->parent->right = q;
        }

        fixheight_(p);
        fixheight_(q);
        return q;
    }

    static avl_node_* rotateLeft_(avl_node_* q) noexcept {
        avl_node_* p = q->right;
        avl_node_* pl = p->left;

        p->left = q;
        p->parent = q->parent;

        q->right = pl;
        q->parent = p;
        if (pl) pl->parent = q;

        if (p->parent) {
            if (p->parent->left == q) p->parent->left = p;
            else if (p->parent->right == q) p->parent->right = p;
        }

        fixheight_(q);
        fixheight_(p);
        return p;
    }

    static avl_node_* balance_(avl_node_* n) noexcept {
        fixheight_(n);
        const int bf = bfactor_(n);

        if (bf == 2) {
            if (bfactor_(n->right) < 0) n->right = rotateRight_(n->right);
            return rotateLeft_(n);
        }
        if (bf == -2) {
            if (bfactor_(n->left) > 0) n->left = rotateLeft_(n->left);
            return rotateRight_(n);
        }
        return n;
    }

    avl_node_* insert_(avl_node_* n, avl_node_* parent, const Key& key, const T& value, bool& inserted) noexcept {
        if (!n) {
            inserted = true;
            avl_node_* x = new avl_node_(key, value);
            x->parent = parent;
            return x;
        }

        if (key < n->pr.first) {
            n->left = insert_(n->left, n, key, value, inserted);
        } else if (key > n->pr.first) {
            n->right = insert_(n->right, n, key, value, inserted);
        } else {
            return n;
        }

        auto* res = balance_(n);
        if (res->left) res->left->parent = res;
        if (res->right) res->right->parent = res;
        res->parent = parent;
        return res;
    }

    avl_node_* erase_(avl_node_* n, const Key& key, bool& erased) noexcept {
        if (!n) return nullptr;

        if (key < n->pr.first) {
            n->left = erase_(n->left, key, erased);
            if (n->left) n->left->parent = n;
        } else if (key > n->pr.first) {
            n->right = erase_(n->right, key, erased);
            if (n->right) n->right->parent = n;
        } else {
            erased = true;
            avl_node_* l = n->left;
            avl_node_* r = n->right;
            avl_node_* p = n->parent;
            delete n;

            if (!r) {
                if (l) l->parent = p;
                return l;
            }

            avl_node_* m = minValueNode_(r);
            m->right = removeMin_(r);
            if (m->right) m->right->parent = m;
            m->left = l;
            if (m->left) m->left->parent = m;
            m->parent = p;

            auto* res = balance_(m);
            if (res->left) res->left->parent = res;
            if (res->right) res->right->parent = res;
            return res;
        }

        auto* res = balance_(n);
        if (res->left) res->left->parent = res;
        if (res->right) res->right->parent = res;
        return res;
    }

    avl_node_* removeMin_(avl_node_* n) noexcept {
        if (!n) return nullptr;
        if (!n->left) {
            avl_node_* r = n->right;
            avl_node_* p = n->parent;
            delete n;
            if (r) r->parent = p;
            return r;
        }
        n->left = removeMin_(n->left);
        if (n->left) n->left->parent = n;
        auto* res = balance_(n);
        if (res->left) res->left->parent = res;
        if (res->right) res->right->parent = res;
        return res;
    }

    static avl_node_* minValueNode_(avl_node_* n) noexcept {
        if (!n) return nullptr;
        while (n->left) n = n->left;
        return n;
    }

    static avl_node_* maxValueNode_(avl_node_* n) noexcept {
        if (!n) return nullptr;
        while (n->right) n = n->right;
        return n;
    }

    static avl_node_* find_(avl_node_* n, const Key& key) noexcept {
        while (n) {
            if (key < n->pr.first) n = n->left;
            else if (key > n->pr.first) n = n->right;
            else return n;
        }
        return nullptr;
    }

    static void destroy_(avl_node_* n) noexcept {
        if (!n) return;
        destroy_(n->left);
        destroy_(n->right);
        delete n;
    }

    std::size_t size_ = 0;
    avl_node_* root_ = nullptr;
};