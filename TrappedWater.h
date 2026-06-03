#pragma once

#include<vector>
#include <queue>

/* Struct for visiting cells in a priority queue */
struct HeightCell
{
	int Row;
	int Col;
	int Height;

	HeightCell(int InRow, int InCol, int InHeight)
	{
		Row = InRow;
		Col = InCol;
		Height = InHeight;
	}

	bool operator<(const HeightCell& Other) const
	{
		return Other.Height < Height;
	}
};

/* Calculate trapped rain water in a 2D array */
int TrappedWater(std::vector<int>& Heights);

/* Calculate trapped rain water in a 3D array. Assumes all values are greater or equal to zero */
int TrappedWater3D(std::vector<std::vector<int>>& Heights);

/* Helper function for visiting a cell in calculating 3D trapped water. Returns the trapped water for the cell */
int TrappedWater3D_VisitCellHelper(HeightCell& InAdjacentCell,
	int ColDelta,
	int RowDelta,
	std::priority_queue<HeightCell>& BoundaryCells,
	std::vector<std::vector<int>>& Heights,
	int Width,
	int Height);