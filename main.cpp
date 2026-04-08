#include <iostream>
#include <cstdio>

using namespace std;

struct Node {
    int val;
    Node* next;
    Node(int v = 0, Node* n = nullptr) : val(v), next(n) {}
};

struct LinkedList {
    Node* head;
    
    LinkedList() {
        head = new Node();
    }
    
    void initialize() {
        int n;
        if (scanf("%d", &n) != 1) return;
        Node* tail = head;
        for(int i = 0; i < n; i++) {
            int val;
            scanf("%d", &val);
            tail->next = new Node(val);
            tail = tail->next;
        }
    }

    void insert(int i, int x) {
        Node* curr = head;
        for(int j = 0; j < i && curr->next != nullptr; j++) {
            curr = curr->next;
        }
        Node* newNode = new Node(x, curr->next);
        curr->next = newNode;
    }

    void erase(int i) {
        Node* curr = head;
        for(int j = 0; j < i - 1 && curr->next != nullptr; j++) {
            curr = curr->next;
        }
        if (curr->next != nullptr) {
            Node* temp = curr->next;
            curr->next = temp->next;
            delete temp;
        }
    }

    void swap() {
        Node* curr = head;
        while (curr->next != nullptr && curr->next->next != nullptr) {
            Node* first = curr->next;
            Node* second = first->next;
            
            first->next = second->next;
            second->next = first;
            curr->next = second;
            
            curr = first;
        }
    }

    void moveback(int i, int x) {
        if (i == 0 || x == 0) return;
        
        Node* curr = head;
        for(int j = 0; j < i && curr->next != nullptr; j++) {
            curr = curr->next;
        }
        Node* endA = curr;
        if (endA == head) return;
        
        for(int j = 0; j < x && curr->next != nullptr; j++) {
            curr = curr->next;
        }
        Node* endB = curr;
        if (endA == endB) return;
        
        Node* startA = head->next;
        Node* startB = endA->next;
        Node* startC = endB->next;
        
        head->next = startB;
        endB->next = startA;
        endA->next = startC;
    }

    int query(int i) {
        Node* curr = head;
        for(int j = 0; j < i && curr->next != nullptr; j++) {
            curr = curr->next;
        }
        if (curr != head) return curr->val;
        return -1;
    }

    void printAll() {
        Node* curr = head->next;
        bool first = true;
        while (curr != nullptr) {
            if (!first) printf(" ");
            printf("%d", curr->val);
            first = false;
            curr = curr->next;
        }
        printf("\n");
    }

    void ClearMemory() {
        Node* curr = head;
        while (curr != nullptr) {
            Node* temp = curr;
            curr = curr->next;
            delete temp;
        }
        head = nullptr;
    }
};

int main() {
    LinkedList List;
    int m, op, i, x;
    List.initialize();
    if (scanf("%d", &m) != 1) return 0;
    while(m--) {
        scanf("%d", &op);
        if(op == 1) {
            scanf("%d%d", &i, &x);
            List.insert(i, x);
        }
        else if(op == 2) {
            scanf("%d", &i);
            List.erase(i);
        }
        else if(op == 3) {
            List.swap();
        }
        else if(op == 4) {
            scanf("%d%d",&i, &x);
            List.moveback(i, x);
        }
        else if(op == 5) {
            scanf("%d", &i);
            printf("%d\n", List.query(i));
        }
        else if(op == 6) {
            List.printAll();
        }
    }
    List.ClearMemory();
    return 0;
}
