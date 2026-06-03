#include "TrappedWater.h"

int TrappedWater(std::vector<int>& Heights) {

	// Need at least 3 to form a hole to hold water
	if (Heights.size() <= 2) {
		return 0;
	}

	// Define variables for tracking left and right index and max found while moving inward
	int LeftIndex = 0;
	int RightIndex = static_cast<int>(Heights.size()) - 1;

	int MaxFoundLeft = Heights[LeftIndex];
	int MaxFoundRight = Heights[RightIndex];

	// Amount of water to return
	int TrappedWaterAmount = 0;

	while (LeftIndex < RightIndex - 1) {

		// Move index for the lowest max height found inward
		if (MaxFoundLeft < MaxFoundRight) {

			++LeftIndex;
			int CurrentLeftHeight = Heights[LeftIndex];

			if (CurrentLeftHeight < MaxFoundLeft) {
				// We know the max right value is equal or greater than the left max, so we know the current is in a hole
				TrappedWaterAmount += MaxFoundLeft - CurrentLeftHeight;
			}
			else {
				MaxFoundLeft = CurrentLeftHeight;
			}
		}
		else
		{
			--RightIndex;
			int CurrentRightHeight = Heights[RightIndex];

			if (CurrentRightHeight < MaxFoundRight) {
				// We know the max left value is equal or greater than the right max, so we know the current is in a hole
				TrappedWaterAmount += MaxFoundRight - CurrentRightHeight;
			}
			else {
				MaxFoundRight = CurrentRightHeight;
			}
		}
	}

	return TrappedWaterAmount;
}

int TrappedWater3D(std::vector<std::vector<int>>& Heights) {

	// The array must be at least 3x3 to hold water
	if (Heights.size() <= 2 || Heights[0].size() <= 2) {
		return 0;
	}

	int Height = static_cast<int>(Heights.size());
	int Width = static_cast<int>(Heights[0].size());

	// Create a priority if the lowest height cell in front, then add all boundry cells to the queue
	std::priority_queue<HeightCell> BoundaryCells;

	// Add top and bottom boundary cells
	for (int i = 0; i < Width; ++i) {
		BoundaryCells.push(HeightCell(0, i, Heights[0][i]));
		BoundaryCells.push(HeightCell(Height-1, i, Heights[Height-1][i]));

		// Set visited node to -1 to mark it as visited
		Heights[0][i] = -1;
		Heights[Height - 1][i] = -1;
	}

	// Add left and right boundary cells
	for (int i = 1; i < Height -1; ++i) {
		BoundaryCells.push(HeightCell(i, 0, Heights[i][0]));
		BoundaryCells.push(HeightCell(i, Width-1, Heights[i][Width-1]));

		// Set visited node to -1 to mark it as visited
		Heights[i][0] = -1;
		Heights[i][Width - 1] = -1;
	}

	int TrappedWater = 0;

	while (!BoundaryCells.empty()) {
		HeightCell LowestBoundary = BoundaryCells.top();
		BoundaryCells.pop();

		// Visit each adjacent node and add the trapped water from those cells to the total
		TrappedWater += TrappedWater3D_VisitCellHelper(LowestBoundary, 1,0, BoundaryCells, Heights, Width, Height);
		TrappedWater += TrappedWater3D_VisitCellHelper(LowestBoundary, -1,0, BoundaryCells, Heights, Width, Height);
		TrappedWater += TrappedWater3D_VisitCellHelper(LowestBoundary, 0,1, BoundaryCells, Heights, Width, Height);
		TrappedWater += TrappedWater3D_VisitCellHelper(LowestBoundary, 0,-1, BoundaryCells, Heights, Width, Height);
	}

	return TrappedWater;
}

int TrappedWater3D_VisitCellHelper(HeightCell& InAdjacentCell,
	int ColDelta,
	int RowDelta,
	std::priority_queue<HeightCell>& BoundaryCells,
	std::vector<std::vector<int>>& Heights,
	int Width,
	int Height) {

	int NewCol = InAdjacentCell.Col + ColDelta;
	int NewRow = InAdjacentCell.Row + RowDelta;

	// Check the node to visit is within bounds
	if (NewCol < 0 || NewCol >= Width || NewRow < 0 || NewRow >= Height) {
		return 0;
	}

	// Check the node isn't already visited
	int VisitedHeight = Heights[NewRow][NewCol];
	if (VisitedHeight < 0) {
		return 0;
	}

	// Because we visit the lowest nodes first, we are gaurenteed to visit a node from the lowest neighbor
	int ToReturn = 0;
	if (VisitedHeight < InAdjacentCell.Height) {

		ToReturn = InAdjacentCell.Height - VisitedHeight;
	}

	BoundaryCells.push(HeightCell(NewRow, NewCol, std::max(InAdjacentCell.Height, VisitedHeight)));
	Heights[NewRow][NewCol] = -1;

	return ToReturn;
}