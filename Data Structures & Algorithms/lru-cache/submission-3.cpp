struct Node
{
    int _key;
    Node* _next = nullptr;
    Node* _prev = nullptr;
    Node(int key, Node* prev = nullptr, Node* next = nullptr)
    {
        _key = key;
        _prev = prev;
        _next = next;
    }
};

class LinkedList
{
public:
    Node* appendKey(int key)
    {
        Node* node = new Node(key);
        if (_head == nullptr)
        {
            _head = node;
            _tail = node;
        }
        else
        {
            _tail->_next = node;
            node->_prev = _tail;
            _tail = node;
        }
        return node;
    }

    void deleteNode(Node* node)
    {
        if (_head == nullptr)
        {
            return;
        }

        if (node == _head)
        {
            _head = _head->_next;
        }

        if (node == _tail)
        {
            _tail = _tail->_prev;
        }

        if (node->_prev)
        {
            node->_prev->_next = node->_next;
        }
        if (node->_next)
        {
            node->_next->_prev = node->_prev;
        }

        node->_prev = nullptr;
        node->_next = nullptr;

        delete node;
    }

    // Node* moveToEnd(Node* node)
    // {
    //     if (node == nullptr)
    //     {
    //         return nullptr;
    //     }

    //     int keyToAdd = node->_key;

    //     deleteNode(node);

    //     return appendKey(keyToAdd);
    // }

    void moveToEnd(Node* node)
    {
        if (node == nullptr || node == _tail)
        {
            return;
        }

        if (_head == node)
        {
            _head = _head->_next;
        }

        if (node->_prev)
        {
            node->_prev->_next = node->_next;
        }
        if (node->_next)
        {
            node->_next->_prev = node->_prev;
        }

        node->_prev = _tail;
        node->_next = nullptr;
        _tail->_next = node;
        _tail = node;    
    }

    bool removeLRU(int& returnedKey)
    {
        if (_head == nullptr)
        {
            return false;
        }

        returnedKey = _head->_key;

        deleteNode(_head);

        return true;
    }
private:
    Node *_head = nullptr;
    Node *_tail = nullptr;
};

class LRUCache {
public:
    struct MyValue
    {
        int _value = 0;
        Node* _node = nullptr;
        MyValue() = default;
        MyValue(int value, Node* node = nullptr)
        {
            _value = value;
            _node = node;
        }
    };

    LRUCache(int capacity) 
    {
        _capacity = capacity;
        _size = 0;
    }
    
    int get(int key) 
    {
        if (!_myMap.contains(key))
        {
            return -1;
        }

        int value = _myMap[key]._value;

        _myLinkedList.moveToEnd(_myMap[key]._node);

        return value;
    }
    
    void put(int key, int value) 
    {
        if (_myMap.contains(key)) //update
        {
            _myLinkedList.moveToEnd(_myMap[key]._node);

            _myMap[key]._value = value;
        }
        else // insert
        {
            if (_size == _capacity) // not good
            {
                int returnedKey = 0;
                bool res = _myLinkedList.removeLRU(returnedKey);

                if (res)
                {
                    _myMap.erase(returnedKey);
                    Node* addedNode = _myLinkedList.appendKey(key);

                    _myMap[key]._value = value;
                    _myMap[key]._node = addedNode;
                }
            }
            else // size < capacity
            {
                Node* addedNode = _myLinkedList.appendKey(key);
                _myMap[key]._value = value;
                _myMap[key]._node = addedNode;
                _size++;
            }
        }
    }
private:
    LinkedList _myLinkedList;
    unordered_map<int, MyValue> _myMap;
    size_t _capacity;
    size_t _size;
};
