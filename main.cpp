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
                for(int i=0;i<(int)node->parent->children.size();i++){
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
    void delFromNode(int val,BNode* node){//delete function
        int index = -1;
        for(int i=0;i<(int)node->keys.size();i++){
            if(node->keys[i]==val){
                index = i;
                break;
            }
        }
        if(index==-1){
            cout<<"Data not found"<<"\n";
            return;
        }
        node->keys.erase(node->keys.begin()+index);
        if((int)node->keys.size()>order/2-1){//no underflow
            return;
        }   
        if(node->parent){
            int childno;
            for(int i=0;i<(int)node->parent->children.size();i++){// borrow or merge
                if(node->parent->children[i]==node){
                    childno = i;
                    break;
                }
            }
            if(childno-1>=0 && node->parent->children[childno-1]->keys.size()>order/2-1){//borrow from left
                vector<int>& l = node->parent->children[childno-1]->keys;
                node->keys.insert(node->keys.begin(),l[l.size()-1]);
                node->parent->keys[childno-1]= l[l.size()-1];
                l.pop_back();
                if(!node->isLeaf){
                    vector<BNode*>& lc = node->parent->children[childno-1]->children;
                    node->children.insert(node->children.begin(),lc[lc.size()-1]);
                    node->children[0]->parent = node;
                    lc.pop_back();
                }
            }
            else if(childno+1<node->parent->children.size() && node->parent->children[childno+1]->keys.size()>order/2-1){//borrow from right
                vector<int>& r = node->parent->children[childno+1]->keys;
                node->keys.push_back(r[0]);
                r.erase(r.begin());
                node->parent->keys[childno]=r[0];
                if(!node->isLeaf){
                    vector<BNode*>& rc = node->parent->children[childno+1]->children;
                    node->children.push_back(rc[0]);
                    node->children[node->children.size()-1]->parent = node;
                    rc.erase(rc.begin());
                }
            }
            else{//merge
                if(childno>0){
                    vector<int>& l = node->parent->children[childno-1]->keys;
                    if(!node->isLeaf){
                        l.push_back(node->parent->keys[childno-1]);
                        vector<BNode*>& lc = node->parent->children[childno-1]->children;
                        for(auto& it:node->children){
                            it->parent = node->parent->children[childno-1];
                        }
                        lc.insert(lc.end(),node->children.begin(),node->children.end());
                    }
                    l.insert(l.end(),node->keys.begin(),node->keys.end());
                    int newval = node->parent->keys[childno-1];
                    BNode* newnode = node->parent;
                    delete node;
                    newnode->children.erase(newnode->children.begin()+childno);
                    delFromNode(newval,newnode);
                }
                else if(childno<node->parent->children.size()-1){
                    vector<int>& r = node->parent->children[childno+1]->keys;
                    if(!node->isLeaf){
                        node->keys.push_back(node->parent->keys[childno]);
                        vector<BNode*>& rc = node->parent->children[childno+1]->children;
                        for(auto& it:rc){
                            it->parent = node;
                        }
                        node->children.insert(node->children.end(),rc.begin(),rc.end());
                    }
                    node->keys.insert(node->keys.end(),r.begin(),r.end());
                    int newval = node->parent->keys[childno];
                    BNode* newnode = node->parent;
                    delete node->parent->children[childno+1];
                    newnode->children.erase(newnode->children.begin()+childno+1);
                    delFromNode(newval,newnode);
                }
            }
        }
        else{
            if(node->children.size()==1){
                root = node->children[0];
                root->parent = nullptr;
                delete node;
            }
            else{
                //tree is empty, leave root as empty leaf
            }
        }
    }
    void del(int val){
        BNode* node = search(val);
        if(!node){
            cout<<"Data not found"<<"\n";
            return;
        }
        delFromNode(val, node);
    }
};

int main() {
    BPlusTree tree;
    for(int i=0;i<1000;i++){
        tree.insert(i);
    }
    tree.print(tree.getRoot());
}