#include <stdio.h>

int elevation_cover(int start_elevation, int npath, int path[])  {
  int path_elevation = 0;
  int covered = 0;
  for (int i = 0; i < npath; i++) {
    int elevation = path[i];
    if ( elevation < start_elevation && elevation > path_elevation) {
      covered++;
      path_elevation = elevation;
    }
  }
  return covered;
}

int main() {
  int n, k, x, y;
  scanf("%d %d %d %d", &n, &k, &x, &y);
  
  int map[n][n];
  int peak_elevation = 0;
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++) {
      int elevation;
      scanf("%d", &elevation);
      if (elevation > peak_elevation)
	peak_elevation = elevation;
      map[i][j] = elevation;
    }

  x--, y--; // set the position 0 based
  int nsites = 0;
  int sites[2 * n - 2];
  
  for (int yy = y + 1; yy < n; yy++) // right
    if (map[x][yy] == peak_elevation) break;
    else sites[nsites++] = 10 * x + yy + 11;
  
  for (int yy = y - 1; yy >= 0; yy--) // left
    if (map[x][yy] == peak_elevation) break;
    else sites[nsites++] = 10 * x + yy + 11;
  
  for (int xx = x - 1; xx >= 0; xx--) // up
    if (map[xx][y] == peak_elevation) break;
    else  sites[nsites++] = 10 * xx + y + 11;
  
  for (int xx = x + 1; xx < n; xx++) // down
    if (map[xx][y] == peak_elevation) break;
    else sites[nsites++] = 10 * xx + y + 11;
  
  if (nsites == 0) {
    // 没有地方可以建立灯塔
    printf("%d", -1);
  } else {
    int max_covered = 0;
    for (int i = 0; i < nsites; i++) {
      int siteid = sites[i];
      x = (siteid - 11) / 10;
      y = (siteid - 11) % 10;
      
      int light_elevation = map[x][y] + k;
      int covered = 0; // build site is covered

      int path[n];
      int npath;
  
      npath = 0;  // walk right: fixed x, y++
      for (int yy = y + 1; yy < n; yy++) path[npath++] = map[x][yy];
      int right =  elevation_cover(light_elevation, npath, path);
  
      npath = 0;  // walk left: fixed x, y--
      for (int yy = y - 1; yy >= 0; yy--) path[npath++] = map[x][yy];
      int left =  elevation_cover(light_elevation, npath, path);
  
 
      npath = 0; // walk up: fixed y, x--
      for (int xx = x - 1; xx >= 0; xx--) path[npath++] = map[xx][y];
      int up =  elevation_cover(light_elevation, npath, path);

      npath = 0; // walk down: fixed y, x++
      for (int xx = x + 1; xx < n; xx++) path[npath++] = map[xx][y];
      int down =  elevation_cover(light_elevation, npath, path);

      covered = right + left + up + down;
      printf("siteid = %d, x = %d, y = %d, left =%d, right=%d, up=%d, down=%d, light_elevation = %d, covered = %d\n", siteid, x, y, left, right, up, down, light_elevation, covered);
      
      if (covered > max_covered) max_covered = covered;
    }
    
    printf("%d\n", max_covered);
  }
}
