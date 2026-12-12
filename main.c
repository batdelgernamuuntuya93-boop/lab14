#include "DS.h"

int main()
{
	int n, m;
	scanf("%d%d", &n, &m);

	WeightedUF uf;
	uf_init(&uf, n * n + 2);          
	int s = n * n;
    int t = n * n + 1;
	return 0;
}
