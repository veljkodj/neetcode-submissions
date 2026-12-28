* A linked list is used primarily because of the $O(1)$ constraint; the idea is that elements closer to the front are LRU (least recently used), and those closer to the back are MRU (most recently used).
  - A singly linked list could theoretically be used (if you remember the trick for deleting a node given only a pointer to that node), however because of:
    1. Easier "relinking" of the list and easy access to the current node's predecessor
    2. My own design choice to introduce a `map<key, {value, Node*}>`, where `Node*` points directly to a specific element in the list

  using a **DOUBLY LINKED LIST** is the better option.

* On a `get` call or when updating the value for an existing `key`, the corresponding node is "relinked" to the very end of the list (avoiding deallocating the node and reallocating a new one).
* A node is removed from the list when inserting a new `key` while `capacity == size`.