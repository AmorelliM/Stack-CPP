#include "LinkedStack.h"

template< class ItemType>

LinkedStack<ItemType>::LinkedStack(){

    top = nullptr;

}

    template<class ItemType>
    bool LinkedStack<ItemType>::isEmpty() const
    {
        return top == nullptr;

    }

    template<class ItemType>
    bool LinkedStack<ItemType>::push(const ItemType& newEntry)
    {
        Node<ItemType>* newNode = new Node<ItemType>(newEntry);
        
        if(newNode == nullptr)
        {
            return false;
        }
           
            newNode->setNext(top);
           
           top = newNode;

            return true;
        

        
    }

    template<class ItemType>
    bool LinkedStack<ItemType>::pop()
    {
        if(isEmpty())
        {
            return false;
        }

        Node<ItemType>* deleteNode = top;

        top = top->getNext();

        delete deleteNode;
        return true;

    }
    
    template<class ItemType>
    ItemType LinkedStack<ItemType>::peek() const
    {   
            return top->getItem();

    }

    template<class ItemType>
    LinkedStack<ItemType>::~LinkedStack()
    {
             while (!isEmpty()) { 
             pop();
          }

    }