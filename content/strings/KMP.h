/**
 * Author: Arthur Botelho
 * Description: KMP automaton, with DFA and NFA versions. DFA requires
 *  characters from 0 to A (exclusive).
 * Time: O(N * A) DFA, O(N + M) amortized NFA, where M is the fed text
 * Status: tested at Codeforces
*/

template<class S> struct KMP_NFA {
	int n; S p; vector<int> nb;
	KMP_NFA(const S & s) : n(sz(s)), p(s), nb(n+1) {
		rep(i,1,n)nb[i+1] = nxt(nb[i], p[i]);
	}
	template<class C> int nxt(int i, C c){
		for(;i;i=nb[i])if (p[i]==c)return i+1;
		return p[0] == c;
	}
};

template<int A> struct KMP_DFA {
	int n; vector<int> nb; vector<array<int, A>> dfa;
	template<class S> KMP_DFA(const S & s): n(sz(s)), nb(n+1), dfa(n+1) {
		rep(i,0,n+1)rep(c,0,A)
			if (i == n || s[i] != c)dfa[i][c] = dfa[nb[i]][c];
			else nb[i+1] = dfa[nb[i]][c], dfa[i][c] = i+1;
	}
};
