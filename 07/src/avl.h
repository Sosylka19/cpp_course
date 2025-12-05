#include <functional>
#include <utility>
#include <iostream>


template <class Iter>
class BiIterator
{
    using iterator_category = std::bidirectional_iterator_tag;
    using pointer = Iter*;
    using reference = Iter&;
    using difference_type = std::ptrdiff_t;
    using value_type = Iter;

    pointer current_ = nullptr;
public:
    BiIterator(pointer current): current_(current) {}

    BiIterator& operator=(const BiIterator& other)=delete;

    reference operator*() const
    {
        return *current_;
    }

    void operator++()
    {   
        if (current_ -> right)
        {
            current_ = current_-> right;
            while (current_ -> left)
            {
                current_ = current_-> left; 
            }
            return current_;
        }
        Iter* parent = current_-> parent;
        while (parent && current_ == parent-> right)
        {
            current_ = parent;
            parent = parent-> parent;
        }
        return parent;
    }

    void operator--()
    {
        if (current_ -> left)
        {
            current_ = current_-> left;
            while (current_ -> right)
            {
                current_ = current_-> right; 
            }
            return current_;
        }
        Iter* parent = current_-> parent;
        while (parent && current_ == parent-> left)
        {
            current_ = parent;
            parent = parent-> parent;
        }
        return parent;
    }

    bool operator==(const BiIterator& other) const
    {
        return (current_ == other.current_);
    }
};

template <class Key, 
        class T, 
        class Compare = std::less<Key>, 
        class Allocator = std::allocator<std::pair<const Key, T>>
        >
class avl
{
    struct avl_node_
    {
        avl_node_* left;
        avl_node_* right;
        avl_node_* parent;
        std::pair<Key, T> pr;
        std::size_t height;
        avl_node_(Key key, T value): left(nullptr), right(nullptr),parent(nullptr) 
        {
            pr.first = key;
            pr.second = value; 
            height = 1;
        }
    };
public:
    avl() {}
    avl(Key key, T value) 
    {
        root_ = new avl_node_(key, value);
        size_ = 1;
    }
    T& operator[](Key key) noexcept
    {
        avl_node_* node = find_(root_, key);
        if (node)
        {
            return node-> pr.second;
        }
        else
        {
            BiIterator<avl_node_> it = insert(key, T());
            return (*it).pr.second;
        }
    }
    T& at(const Key& key)
    {
        avl_node_* node = find_(root_, key);
        if (node)
        {
            return node->pr.second;
        }
        else
        {
            throw std::out_of_range("Key not found");
        }
    }
    std::size_t size() const noexcept
    {
        return size_;
    }
    bool empty() const noexcept
    {
        return size_ == 0;
    }
    void clear() noexcept
    {
        size_ = 0;
        root_ = nullptr;
    }
    BiIterator<avl_node_> insert(const Key& key, const T& value)
    {   
        size_++;
        if (!root_)
        {
            root_ = new avl_node_(key, value);
            return BiIterator<avl_node_>(root_);
        }
        return BiIterator<avl_node_>(insert_(root_, key, value));
    }
    void erase(const Key& key) noexcept
    {
        if (size_ == 0) return;
        size_--;
        remove_(root_, key);
    }
    BiIterator<avl_node_> find(const Key& key) noexcept
    {
        return BiIterator<avl_node_>(find_(root_, key));
    }
    bool contains(const Key& key, const T& value)
    {
        auto b = find_(root_, key);
        if (b && (*b).pr.second == value) return true;
        return false;
    }
    BiIterator<avl_node_> begin() noexcept
    {
        return BiIterator<avl_node_>(minValueNode_(root_));
    }
    BiIterator<avl_node_> end() noexcept
    {
        return BiIterator<avl_node_>(nullptr);
    }
    BiIterator<avl_node_> rbegin() noexcept
    {
        if (!root_) return end();
        avl_node_* tmp = root_;
        while (tmp->right)
        {
            tmp = tmp-> right;
        }
        return BiIterator<avl_node_>(tmp);
    }
    BiIterator<avl_node_> rend() noexcept
    {
        BiIterator<avl_node_>(nullptr);
    }


private:

    std::size_t height_(avl_node_* node) const noexcept
    {
        return node ? node->height: 0;
    }

    int bfactor_(avl_node_* node) const noexcept
    {   
        if (!node -> left || !node->right) return 0;
        return (node->left)->height - (node->right)->height;
    }

    void fixheight_(avl_node_* node)
    {
        std::size_t hl = height_(node->left);
        std::size_t hr = height_(node->right);
        node->height = (hl > hr ? hl: hr) + 1;
    }

    avl_node_* rightRotate_(avl_node_* p) noexcept
    {
        avl_node_* q = p->left;
        p->left = q->right;
        q->right = p;
        fixheight_(p);
        fixheight_(q);
        return q;

    }

    avl_node_* leftRotate_(avl_node_* q) noexcept
    {
        avl_node_* p = q->right;
        q->right = p->left;
        p->left = q;
        fixheight_(q);
        fixheight_(p);
        return p;
    }

    avl_node_* balance_(avl_node_* node)
    {
        fixheight_(node);
        if (bfactor_(node) == 2)
        {
            if (bfactor_(node->right) < 0)
            {
                node->right = rightRotate_(node->right);
            }
            return leftRotate_(node);
        }
        else if (bfactor_(node) == -2)
        {
            if (bfactor_(node->left) > 0)
            {
                node->left = leftRotate_(node->left);
            }
            return rightRotate_(node);
        }
        return node;
    }

    avl_node_* insert_(avl_node_* node, const Key& key, const T& value) noexcept
    {
        if (!node) return new avl_node_(key, value);
        if (key < node->pr.first)
        {
            node->left = insert_(node->left, key, value);
        }
        else
        {
            node->right = insert_(node->right, key, value);
        }
        return balance_(node);
    }

    avl_node_* minValueNode_(avl_node_* node) const noexcept
    {   
        return node->left ? minValueNode_(node->left): node;
    }

    avl_node_* find_(avl_node_* node, Key key) const noexcept
    {
        if (!node) return nullptr;
        if (key < node -> pr.first)
        {
            return find_(node -> left, key);
        }
        else if (key > node -> pr.first)
        {

            // std::cout << "Going right" << key << " " << node -> pr.first << std::endl;
            return find_(node -> right, key);
        }
        return node;
    }
    avl_node_* removeMin(avl_node_* node) 
    {
        if (!(node -> left)) return node-> right;
        node-> left = removeMin(node->left);
        return balance_(node);
    }
    avl_node_* remove_(avl_node_* node, const Key& key) noexcept
    {
        if (!node) return nullptr;
        if (key < node -> pr.first)
        {
            node->left = remove_(node->left, key);
        }
        else if (key > node -> pr.first)
        {
            node-> right = remove_(node->right, key);
        }
        else
        {
            avl_node_* l = node -> left;
            avl_node_* r = node -> right;
            delete node;

            if ( !r ) return l;
            avl_node_* min = minValueNode_(r);
            min -> right = removeMin(r);
            min -> left = l;
            return balance_(min);
        }
        return balance_(node);
    }

    std::size_t size_ = 0;
    avl_node_* root_ = nullptr;  
};