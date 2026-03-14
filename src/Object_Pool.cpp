#include<cstddef>
#include<atomic>
#include<array>

using namespace std;

class Object_Pool{
    public:
            class Node{
            public:
            int value;
            Node* next;
            Node():value(0),next(nullptr){};
            Node(int val):value(val),next(nullptr){};
        };
    private:
    static constexpr size_t POOL_SIZE=4;
    array<Node,POOL_SIZE> storage_;
    atomic<Node*> head;

    public:
        Object_Pool():head(nullptr){
            for(size_t i=0;i+1<POOL_SIZE;i++){
                storage_[i].next=&storage_[i+1];
            }
            storage_[POOL_SIZE-1].next=nullptr;
            head.store(&storage_[0],memory_order_release);
        }

        Node* acquire(){
            Node* oldHead= head.load(memory_order_acquire);

            while(oldHead!=nullptr){
                Node* next=oldHead->next;

                if(head.compare_exchange_weak(
                    oldHead,
                    next,
                    memory_order_acq_rel,
                    memory_order_acquire
                )){return oldHead;}
            }
            return nullptr;
        }

        void release(Node* node){
            if(node==nullptr)
                return;
            
            Node* oldHead=head.load(memory_order_acquire);

            do{
                node->next=oldHead;
            }while(!head.compare_exchange_weak(
                oldHead,
                node,
                memory_order_acq_rel,
                memory_order_acquire
            ));
        }
};