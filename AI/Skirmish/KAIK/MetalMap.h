#ifndef KAIK_METALMAP_HDR
#define KAIK_METALMAP_HDR

#include <vector>

struct AIClasses;

class CResourceMap {
	public:
		CResourceMap(AIClasses* ai);
		~CResourceMap();

		void Init();
		int NumSpotsFound;
		float AverageMetal;
		float3 GetNearestMetalSpot(int builderid, const UnitDef* extractor);
		std::vector<float3> VectoredSpots;

	private:
		void GetMetalPoints();
		void SaveResourceMap();
		bool LoadResourceMap();

		std::string GetCacheName() const;

		float3 BufferSpot;
		bool Stopme;
		int MaxSpots;
		int ResourceMapHeight;
		int ResourceMapWidth;
		int TotalCells;
		int SquareRadius;
		int DoubleSquareRadius;
		int TotalMetal;
		int MaxMetal;
		int TempMetal;
		int coordx;
		int coordy;
		int Minradius;
		int MinMetalForSpot;
		int XtractorRadius; // in metal map units
		int DoubleRadius; // in metal map units
		float XtractorRadiusOrg; // in heightmap units
		unsigned char* MexArrayA;
		unsigned char* MexArrayB;
		unsigned char* MexArrayC;
		int* TempAverage;

		AIClasses* ai;
};


#endif
