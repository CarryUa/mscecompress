#ifndef MSCE_BINARY_TREE_H_
#define MSCE_BINARY_TREE_H_
#include <iostream>
#include <memory>
#include <functional>

namespace msce
{
    template <typename T>
    struct Node
    {
        T data;
        Node *parent;
        Node *left_child;
        Node *right_child;
        Node(T data_, Node *left_child_ = nullptr, Node *right_child_ = nullptr, Node *parent_ = nullptr)
            : data(data_), left_child(left_child_), right_child(right_child_), parent(parent_) {}

        bool is_root()
        {
            return parent == nullptr;
        }
        bool is_leaf()
        {
            return left_child == nullptr && right_child == nullptr;
        }
        bool has_free_child()
        {
            return left_child == nullptr || right_child == nullptr;
        }
        bool is_internal()
        {
            return !is_root() && !is_leaf();
        }

        /// @brief Sets up the pointers of 2 nodes appending to left child.
        /// @param child The child node
        void link_left(Node<T> &child)
        {
            // Unlink existing child
            if (this->left_child != nullptr)
                this->left_child->parent = nullptr;

            this->left_child = &child;
            this->left_child->parent = this;
        }

        /// @brief Sets up the pointers of 2 nodes appending to left child.
        /// @param child The child node
        void link_right(Node<T> &child)
        {
            // Unlink existing child
            if (this->right_child != nullptr)
                this->right_child->parent = nullptr;

            this->right_child = &child;
            this->right_child->parent = this;
        }
    };

    template <typename T>
    class BinaryTree
    {
    private:
        void traverse_in_order_helper(Node<T> *node, std::vector<Node<T> *> &vec)
        {
            if (node == nullptr)
                return;

            if (node->left_child != nullptr)
                traverse_in_order_helper(node->left_child, vec);

            // add self
            vec.push_back(node);

            if (node->right_child != nullptr)
                traverse_in_order_helper(node->right_child, vec);
        }

        void traverse_pre_order_helper(Node<T> *node, std::vector<Node<T> *> &vec)
        {
            if (node == nullptr)
                return;

            vec.push_back(node);

            traverse_pre_order_helper(node->left_child, vec);

            traverse_pre_order_helper(node->right_child, vec);
        }

        void traverse_post_order_helper(Node<T> *node, std::vector<Node<T> *> &vec)
        {
            if (node == nullptr)
                return;

            std::cout << "going left of node: " << node->data << std::endl;
            traverse_post_order_helper(node->left_child, vec);

            std::cout << "going right of node: " << node->data << std::endl;
            traverse_post_order_helper(node->right_child, vec);

            std::cout << "adding self " << node->data << std::endl;
            vec.push_back(node);
        }

        void merge_in_helper(Node<T> *node, Node<T> *merged)
        {
            if (node == nullptr)
                return;

            if (merged == nullptr)
                return;

            if (!node->has_free_child())
                return;

            Node<T> *added = nullptr;

            if (node->left_child == nullptr)
            {
                this->_nodes.push_back(std::make_unique<Node<T>>(merged->data));
                node->link_left(this->_nodes.back());
                added = _nodes.back().get();
            }

            else if (node->right_child == nullptr)
            {
                this->_nodes.push_back(std::make_unique<Node<T>>(merged->data));
                node->link_right(this->_nodes.back());
                added = _nodes.back().get();
            }

            merge_in_helper(added, merged->left_child);
            merge_in_helper(added, merged->right_child);
        }

        void get_subtree_helper(Node<T> *node, Node<T> *created_node, BinaryTree<T> &new_tree)
        {
            if (node == nullptr)
                return;
            if (created_node == nullptr)
                return;

            Node<T> *new_node = nullptr;

            if (node->left_child != nullptr)
            {
                new_node = new_tree.insert(node->left_child->data);
                created_node->link_left(new_node);
                get_subtree_helper(node->left_child, new_node, new_tree);
            }
            if (node->right_child != nullptr)
            {
                new_node = new_tree.insert(node->right_child->data);
                created_node->link_right(new_node);
                get_subtree_helper(node->right_child, new_node, new_tree);
            }
        }

    public:
        std::vector<std::unique_ptr<Node<T>>> _nodes;
        /// @brief Inserts new node into tree without likning to anything.
        /// @param value The value of new node.
        Node<T> *insert(T value)
        {
            this->_nodes.push_back(std::make_unique<Node<T>>(value));
            return this->_nodes.back().get();
        }

        Node<T> *get_root_node() const
        {
            for (const std::unique_ptr<Node<T>> &node : this->_nodes)
            {
                if (node.get()->parent == nullptr)
                    return node.get();
            }
            return nullptr;
        }

        /// @brief Returns an in-order ordered vector-representation of a binary tree.
        /// @return
        std::vector<Node<T> *> traverse_in_order()
        {
            std::vector<Node<T> *> result;

            traverse_in_order_helper(this->get_root_node(), result);
            return result;
        }

        /// @brief Returns an in-order ordered vector-representation of a binary tree.
        /// @return
        std::vector<Node<T> *> traverse_pre_order()
        {
            std::vector<Node<T> *> result;

            traverse_pre_order_helper(this->get_root_node(), result);
            return result;
        }

        /// @brief Returns an in-order ordered vector-representation of a binary tree.
        /// @return
        std::vector<Node<T> *> traverse_post_order()
        {
            std::vector<Node<T> *> result;

            traverse_post_order_helper(this->get_root_node(), result);
            return result;
        }

        /// @brief Merges other tree into this tree.
        /// @param merge_at The designation node. Must be nullptr.
        /// @param other The other tree.
        void merge_in(Node<T> *merge_at, BinaryTree<T> other)
        {
            if (merge_at != nullptr)
                return;

            merge_in_helper(merge_at, other.get_root_node());
        }

        BinaryTree<T> get_subtree(Node<T> *starts_at)
        {
            BinaryTree<T> new_tree;

            if (starts_at == nullptr)
                return new_tree;

            auto new_root = new_tree.insert(starts_at->data);
            get_subtree_helper(starts_at, new_root, new_tree);

            return new_tree;
        }
    };
}

#endif // MSCE_BINARY_TREE_H_