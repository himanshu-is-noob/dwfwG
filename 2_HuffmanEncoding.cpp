#include<iostream>
#include<queue>
#include<unordered_map>

using namespace std ;

class Node{
    public :
    Node* left , *right ;
    char ch ;
    int freq ;

    Node(char c , int f){
        ch = c ;
        freq = f ;
        left = right = NULL;
    }
};

class Compare{
    public:
    bool operator()(Node* a , Node* b){
        return a->freq > b->freq ;
    }
};

class Huffman{
    public :
    void printCodes(Node* root , string code){
        if(!root) return ;
        if(root -> ch != '$'){
            cout << root -> ch << " : " << code << endl ; 
        }
        printCodes(root->left , code+"0");
        printCodes(root->right , code+"1");
    }

    void encode(string text){
        unordered_map<char,int>freq ;
        for(auto c: text) freq[c]++ ;
        
        priority_queue<Node* , vector<Node*> , Compare> pq ;

        for(auto p : freq){
            pq.push(new Node(p.first , p.second));
        }

        while(pq.size() > 1){
            Node* l = pq.top() ; pq.pop() ;
            Node* r = pq.top() ; pq.pop() ;
            Node* parent = new Node('$' , l->freq + r->freq );
            parent -> left = l ;
            parent -> right = r ;

            pq.push(parent);
        }
        cout << "Huffman Codes :" << endl ;
        printCodes(pq.top() , "" ) ;
    }
};

int main()
{
    Huffman h ;
    h.encode("Huffman");
    return 0 ;
}