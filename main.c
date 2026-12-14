#include "DS.h"

int main()
{
	int n, m;
	if (scanf("%d%d", &n, &m) != 2 || n <= 0 || m < 0)
		return 1;

	WeightedUF uf;
	int cells = n * n;
	uf_init(&uf, cells + 2);
	int s = n * n;
	int t = n * n + 1;
	char *open = calloc((size_t)cells, sizeof(*open));
	if (open == NULL) {
		fprintf(stderr, "Unable to allocate grid\n");
		free(uf.id);
		free(uf.sz);
		return 1;
	}

	const int dx[] = {-1, 1, 0, 0};
	const int dy[] = {0, 0, -1, 1};
	int answer = -1;

	for (int step = 1; step <= m; step++) {
		int x, y;
		if (scanf("%d%d", &x, &y) != 2)
			break;

		int cell = x * n + y;
		if (!open[cell]) {
			open[cell] = 1;

			if (x == 0)
				uf_union(&uf, s, cell);
			if (x == n - 1)
				uf_union(&uf, t, cell);

			for (int d = 0; d < 4; d++) {
				int nx = x + dx[d];
				int ny = y + dy[d];
				if (nx >= 0 && nx < n && ny >= 0 && ny < n) {
					int neighbor = nx * n + ny;
					if (open[neighbor])
						uf_union(&uf, cell, neighbor);
				}
			}
		}

		if (uf_find(&uf, s) == uf_find(&uf, t)) {
			answer = step;
			break;
		}
	}

	printf("%d\n", answer);
	free(open);
	free(uf.id);
	free(uf.sz);
	return 0;
}
