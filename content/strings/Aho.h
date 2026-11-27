/**
 * Author: Arthur Botelho
 * Description: Aho-Corasick. A is the alphabet size (characters 0-A, usually do s[i] -= 'a').
 *  nb is the vertex of the next existing suffix in the trie,
 *  and rnb is the next suffix that is an input string. Remember that rnb tree has depth sqrt.
 *  term marks if is input string. add function retuns the index of vertex for that string, the
 *  mapping between vertices and string, including repetitions, is done by the user, not the API.
 *  0 is the initial state and also the link tree root. Note that aut[0][i] = nb[0] = 0 in the 
 *  beginning is important for the construction, be careful if changing.
 * Time: O(N * A) build, where N is the sum of sizes of strings
 * Memory: O(N * A)
 * Status: tested at CF 963D
 */

template<int A> struct Aho {
    vector<array<int, A>> trie, aut;
    vector<int> nb, rnb;
    vector<bool> term; //reserve 1 + sum of |s|
    Aho(): trie(1), aut(1), nb(1), rnb(1), term(1) {}
    int new_node(){
		trie.eb(); aut.eb(); nb.eb(); rnb.eb(); term.eb();
        return sz(trie)-1;
    }
    template<class S> int add(const S& str){
        int v = 0;
        for(auto c : str)
            if (trie[v][c])v = trie[v][c];
            else v = trie[v][c] = new_node();
        return term[v] = 1, v;
    }
    void build(){
        queue<int> bfs; bfs.push(0);
        while(not bfs.empty()){
            int v = bfs.front(), u = nb[v]; 
            rnb[v] = term[u] ? u : rnb[u]; bfs.pop();
            for(int c = 0; c < A; c++){
                int f = trie[v][c], uf = aut[u][c];
                if (f)aut[v][c] = f, nb[f] = uf, bfs.push(f);
                else aut[v][c] = uf;
            }
        }
    }
};
