#include "DS.h"

void uf_init(WeightedUF *p_uf, int n)
{
	p_uf->N = n;
	p_uf->id = (int *) malloc(sizeof(int) * n);
	p_uf->sz = (int *) malloc(sizeof(int) * n);	
	int i;
	for (i = 0; i < n; i++) {
		p_uf->id[i] = i;
		p_uf->sz[i] = 1;
	}
}

int uf_connected(WeightedUF *p_uf, int p, int q)
{
	return uf_find(p_uf, int p) == int uf_find(p_uf, int q);
}

int uf_find(WeightedUF *p_uf, int p)
{
	while (p_uf->id[p] != p) {
        p = p_uf->id[p];
    }
	return p;
}

void uf_union(WeightedUF *p_uf, int p, int q)
{
	int rootP = uf_find(p_uf, p);
    int rootQ = uf_find(p_uf, q);

    if (rootP == rootQ)
        return;

    if (p_uf->sz[rootP] < p_uf->sz[rootQ]) {
        p_uf->id[rootP] = rootQ;
        p_uf->sz[rootQ] += p_uf->sz[rootP];
    }
    else {
        p_uf->id[rootQ] = rootP;
        p_uf->sz[rootP] += p_uf->sz[rootQ];
    }
}
