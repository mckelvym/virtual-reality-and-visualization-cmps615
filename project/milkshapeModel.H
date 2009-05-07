// Mark McKelvy (jmm0468)
// CMPS615

/*
 *  From CajunBot visualizer source code: 2009-04-22.
 *  Unedited.
 */

#ifndef MILKSHAPEMODEL_H
#define MILKSHAPEMODEL_H

#include <fstream>
#include "model.H"

class MilkshapeModel : public Model
{
	public:
		/*	Constructor. */
		MilkshapeModel();

		/*	Destructor. */
		~MilkshapeModel();

		bool loadModelData(const char *filename);
};
#endif // ndef MILKSHAPEMODEL_H
