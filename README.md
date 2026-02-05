# Find Maximum Area Rectangle in Matrix

Given a grid (matrix) containing free cells (.) and obstacles (#), and a list of rectangle dimensions, find which rectangle from the list can be placed axis-aligned entirely on free cells and has the largest area. Output the dimensions of that rectangle.

## Input format
- First line: two integers R C — number of rows and columns.
- Next R lines: each a string of length C consisting of '.' and '#'.
- Next line: integer N — number of candidate rectangles.
- Next N lines: two integers per line W H — width and height (order consistent with input).

## Output
- Output the dimensions of the selected rectangle (`W H`) that can be placed on the grid without overlapping obstacles and has the maximum area among the candidates that fit.
- If no candidate fits, output an appropriate indicator (for example `0 0`).

## Notes
- Rectangles are placed axis-aligned; rotations are allowed only if both orientations are provided in the input list.
- If multiple rectangles have the same maximal area, any one of them may be returned (or apply a deterministic tie-breaker such as the first encountered).

## Examples

Example 1
Input:
```
6 16
################
#..#...........#
#......#.......#
#......#.......#
#......#....####
#########..#####
4
3 3
4 6
15 2
2 7
```
Output:
```
2 7
```

Example 2
Input:
```
13 32
################################
#......##............##........#
#......##............##........#
#......##............##........#
#......##....################..#
#..######.....#................#
#..............................#
#..######.............###......#
#......####...........###......#
#......##.....#.......###.....##
#......##.....#...............##
#......##.....#............#####
#################.##############
4
3 3
3 6
15 2
7 7
```
Output:
```
7 7
```