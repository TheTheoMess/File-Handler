#include <bits/stdc++.h>
using namespace std;
class BNode{
public:
    vector<int> keys;
    vector<BNode*> children;
    bool isLeaf;
    BNode* parent;
    BNode(){
        isLeaf=false;
        parent = nullptr;
    }
    BNode(bool leaf){
        isLeaf = leaf;
        parent = nullptr;
    }
};
class BPlusTree{
private:
    BNode* root;
    int order = 64;
public:
    BPlusTree(){
        root = new BNode(true);
    }
    BNode* getRoot(){
        return root;
    }
    void print(BNode* ptr){
        if(!ptr){
            cout<<"nullptr";
            return;
        }
        queue<BNode*> q;
        q.push(ptr);
        int cnt = 1;
        while(!q.empty()){
            int newcnt=0;
            for(int i=0;i<cnt;i++){
                BNode* curr = q.front();
                q.pop();
                for(int j=0;j<(int)curr->keys.size();j++){
                    cout<<curr->keys[j];
                    if(j!=(int)curr->keys.size()-1){
                        cout<<",";
                    }
                }
                for(int j=0;j<(int)curr->children.size();j++){
                    q.push(curr->children[j]);
                    newcnt++;
                }
                if(i!=cnt-1){
                    cout<<"->";
                }
            }
            cout<<"\n";
            cnt = newcnt;
        }
    }
    BNode* search(int val){
        BNode* ptr = root;
        while(ptr){
            if(ptr->isLeaf){//leaf node
                for(int i=0;i<(int)ptr->keys.size();i++){
                    if(ptr->keys[i]==val){
                        return ptr;
                    }
                }
                return ptr;
            }
            else if((int)ptr->keys.size()+1!=(int)ptr->children.size()){
                cout<<"Malformed Node"<<"\n";
                return nullptr;
            }
            else{
                if(val>=ptr->keys[(int)ptr->keys.size()-1]){
                    ptr = ptr->children[ptr->children.size()-1];
                    continue;
                }
                for(int i=0;i<(int)ptr->keys.size();i++){
                    if(ptr->keys[i]>val){
                        ptr = ptr->children[i];
                        break;
                    }
                }
            }
        }
        return ptr;
    }
    void insertToNode(int val, BNode* node){
        if(!node){
            cout<<"Possible Data Corruption"<<"\n";
            return;
        }
        bool free = true;
        for(int i=0;i<(int)node->keys.size();i++){
            if(val<node->keys[i]){
                free = false;
                node->keys.insert(node->keys.begin()+i,val);
                break;
            }
        }
        if(free){
            node->keys.push_back(val);
        }
        if(node->keys.size()==order){
            int internal=0;
            if(!node->isLeaf){
                internal++;
            }
            int val_up = node->keys[order/2];
            vector<int> l(node->keys.begin(),node->keys.begin()+order/2);
            vector<int> r(node->keys.begin()+order/2+internal,node->keys.end());
            BNode* ln = new BNode(node->isLeaf);
            BNode* rn = new BNode(node->isLeaf);
            ln->keys = l;
            rn->keys = r;
            if(!node->isLeaf){
                vector<BNode*> lc(node->children.begin(),node->children.begin()+order/2+1);
                vector<BNode*> rc(node->children.begin()+order/2+1, node->children.end());
                ln->children = lc;
                rn->children = rc; 
                for(auto it:lc){
                    it->parent = ln;
                }
                for(auto it:rc){
                    it->parent = rn;
                }
            }
            if(!node->parent){
                BNode* head = new BNode();
                root = head;
                head->keys.push_back(val_up);
                ln->parent = head;
                rn->parent = head;
                head->children = {ln,rn};
            }
            else{
                for(int i=0;i<node->parent->children.size();i++){
                    if(node==node->parent->children[i]){
                        node->parent->children[i] = ln;
                        node->parent->children.insert(node->parent->children.begin()+i+1,rn);
                        ln->parent = node->parent;
                        rn->parent = node->parent;
                        delete node;
                        insertToNode(val_up,rn->parent);
                    }
                }
            }
        }
    }
    void insert(int val){
        BNode* node = search(val);
        insertToNode(val,node);
    }
};

int main() {
    BPlusTree tree;
    for(int i=0;i<10000;i++){
        tree.insert(i);
    }
    tree.print(tree.getRoot());
}