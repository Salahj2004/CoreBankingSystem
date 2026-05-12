#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include <stack>

using namespace std;

template <typename T>
class clsDblLinkedList
{
private:
	T _data;
    clsDblLinkedList* _next;
    clsDblLinkedList*_prev;
    void _InsertAtBeginning(clsDblLinkedList*& head, T value) {
        clsDblLinkedList* new_node = new clsDblLinkedList();
        new_node->_data = value;
        new_node->_next = head;
        new_node->_prev = NULL;
        if (head != nullptr) {  
            head->_prev = new_node;
        }
        head = new_node;
    }
     clsDblLinkedList* _FindNode(clsDblLinkedList* head, T value) {
        while (head != NULL) {
            if (head->_data == value)
                return head;
            head = head->_next;
        }cout << "not found\n";
        return NULL;
    }
    void _InsertAfter(clsDblLinkedList*& node, T value) {
        if (node == NULL)
            return;
        clsDblLinkedList* new_node = new clsDblLinkedList();
        new_node->_data = value;
        new_node->_next = node->_next;
        new_node->_prev = node;
        if (node->_next != nullptr) {  
            node->_next->_prev = new_node;
        }
        node->_next = new_node;
    }
    void _InsertAtEnd(clsDblLinkedList*& head, T value) {
        clsDblLinkedList* new_node = new clsDblLinkedList();
        new_node->_data = value;
        new_node->_next = NULL;
        if (head == NULL) {
            new_node->_prev = NULL;
            head = new_node;
            return;
        }
        clsDblLinkedList* Last = head;
        while (Last->_next != NULL)
            Last = Last->_next;
        new_node->_prev = Last;
        Last->_next = new_node;
    }
    void _DeleteNode(clsDblLinkedList*& head, T value) {
        if (head == NULL)
            return;
        if (head->_data == value) {
            head = head->_next;
            return;
        }
        clsDblLinkedList* DelNode = head;
        while (DelNode != NULL && DelNode->_data != value)
            DelNode = DelNode->_next;
        if (DelNode == NULL) {
            cout << value << " not found\n";
            return;
        }
        if (DelNode->_next != NULL)
            DelNode->_next->_prev = DelNode->_prev;
        DelNode->_prev->_next = DelNode->_next;
        delete DelNode;
    }
    void _DeleteFirstNode(clsDblLinkedList*& head) {
        if (head == NULL)
            return;
        if (head->_next == NULL) {
            head = NULL;
            return;
        }head = head->_next;
    }
    void _DeleteLastNode(clsDblLinkedList*& head) {
        if (head == NULL)
            return;
        if (head->_next == NULL) {
            head = NULL;
            return;
        }clsDblLinkedList* Last = head;
        while (Last->_next != NULL)
            Last = Last->_next;
        Last->_prev->_next = NULL;
        delete Last;
    }
    void _PrintList(clsDblLinkedList* head) {
        clsDblLinkedList* Temp = head;
        cout << "\n";
        if (Temp == NULL)
            return;
        while (Temp != NULL) {
            cout << Temp->_data << endl;
            Temp = Temp->_next;
        }cout << "\n\n";
    }
    

protected :
    int _Size = 0;

public :
	void SetData(T Data) {
	    _data=Data;
	}
	T GetData() {
		return _data;
	}
	clsDblLinkedList* GetNext() {
		return _next;
	}
	clsDblLinkedList* GetPrev() {
		return _prev;
	}
    clsDblLinkedList(T Data, clsDblLinkedList* next, clsDblLinkedList* prev)
        : _data(Data), _next(next), _prev(prev) {};
    clsDblLinkedList() {};

    void InsertAtBeginning(T value) {
        _InsertAtBeginning(_next, value);
        _Size++;
    }
     clsDblLinkedList* FindNode(T value) {
        return _FindNode(_next, value);
    }
    void InsertAfter(clsDblLinkedList*& node, T value) {
        _InsertAfter(node, value);
        _Size++;
    }
    void InsertAtEnd(T value) {
        _InsertAtEnd(_next, value);
        _Size++;
    }
    void DeleteNode(T value) {
        _DeleteNode(_next, value);
        _Size--;
    }
    void DeleteFirstNode() {
        _DeleteFirstNode(_next);
        _Size--;
    }
    void DeleteLastNode() {
        _DeleteLastNode(_next);
        _Size--;
    }
    void PrintList() {
        _PrintList(_next);
    }
    int Size() {
        return _Size;
    }
    bool IsEmpty() {
        return (_Size == 0);
    }
    void Clear() {
        while (_Size > 0)
            DeleteFirstNode();
    }
    void Reverse() {
        clsDblLinkedList* node = _next;
        clsDblLinkedList* temp = nullptr;
        while (node != NULL) {
            temp = node->_prev;
            node->_prev = node->_next;
            node->_next = temp;
            node = node->_prev;
        }
        if (temp != NULL)
            _next = temp->_prev;
    }
    clsDblLinkedList* GetNode(int index) {
        clsDblLinkedList* temp = _next;
        for (int i = 0; temp != NULL&&i<_Size; i++) {
            if (i == index)
                return temp;
            temp = temp->_next;
        }
        return NULL;
    }
    T GetItem(int index) {
        clsDblLinkedList* node = GetNode(index);
        if (node == NULL)
            return NULL;
        return node->_data;
    }
    bool UpdateItem(int index, T value) {
        clsDblLinkedList* node = GetNode(index);
        if (node != NULL) {
            node->_data = value;
            return true;
        }
        else {
            cout << "node is NULL\n";
            return false;
        }
    }
    bool InsertAfter(int index, T value) {
        clsDblLinkedList* node2 = GetNode(index);
        if (node2 != NULL) {
            InsertAfter(node2, value);
            return true;
        }
        else
            return false;
    }
};

