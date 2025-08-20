/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | Copyright (C) 1991-2009 OpenCFD Ltd.
     \\/     M anipulation  |
-------------------------------------------------------------------------------
License
    This file is part of OpenFOAM.

    OpenFOAM is free software; you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by the
    Free Software Foundation; either version 2 of the License, or (at your
    option) any later version.

    OpenFOAM is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
    for more details.

    You should have received a copy of the GNU General Public License
    along with OpenFOAM; if not, write to the Free Software Foundation,
    Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301 USA
/*-----------------------------------------------------------------------*\
Class
    Foam::dpneTransportFOAM

Group
    dpneTransportFOAM

Description
    Dual Permeability Non-equilibrium (DPNE) Transport Model
\*-----------------------------------------------------------------------*/

#include "fvCFD.H"
#include "IFstream.H"
#include "OFstream.H"

int main(int argc, char *argv[])
{
    std::clock_t startT= std::clock(); 									//Start Time
    
    argList::addNote
    (
        "DPNE Transport Model"
    );

    #include "setRootCase.H"
    #include "createTime.H"
    #include "createMesh.H"
    #include "createFields.H"
    #include "createTimeControls.H"
    #include "readTimeControls.H"
    
    //------------------------------------------------------------------------------------------------------------------------------//
    
    #include "readModelParameters.H" 									//Reading the model input parameters 
    
    #include "readPicardParameters.H" 									//Reading the input parameters for Picard Iteration Method
    
    //------------------------------------------------------------------------------------------------------------------------------//
        
    label N_ele = mesh.cells().size(); 									//Number of Elements
    
    label nMARK = 0;           	       									//Indicator for Convergence Failure
    
    //Initialization of Picard iteration errors
    scalar err_Ssl2 = 0.0;       	   									
    scalar err_Sfs2 = 0.0;
    scalar err_Sim2 = 0.0;       	   									
    scalar err_Csl = 0.0;
    scalar err_Cfs = 0.0;       	   									
    scalar err_Cim = 0.0;
    scalar error = 0.0;
    
    scalar Pic_tol = delta_tol;
    
    //Initialization of the Stabilization counter
    label sc = 0;				       									
    
    //Initialization of Picard Iteration number   
    label NP = NPl;           	       									
    
    //Initialization of previous time variable
    scalar oldTime = 0.0;
    
    //Initialization of previous time-index variable	  	       									
	label oldTimeIndex = 0;	  	       									
    
    // Initial sorption variables 
    volScalarField Ssl2M = Ssl2;
    volScalarField Sfs2M = Sfs2;
    volScalarField Sim2M = Sim2;
    
    volScalarField Ssl2N = Ssl2;
    volScalarField Sfs2N = Sfs2;
    volScalarField Sim2N = Sim2;
    
    volScalarField Ssl2Nm1 = Ssl2;
    volScalarField Sfs2Nm1 = Sfs2;
    volScalarField Sim2Nm1 = Sim2;
    
    // Initial concentration variables
    volScalarField CslM = Csl;
    volScalarField CfsM = Cfs;
    volScalarField CimM = Cim;
    
    volScalarField CslN = Csl;
    volScalarField CfsN = Cfs;
    volScalarField CimN = Cim;
    
    volScalarField CslNm1 = Csl;
    volScalarField CfsNm1 = Cfs;
    volScalarField CimNm1 = Cim;
    
	//------------------------------------------------------------------------------------------------------------------------------//
	
	//Initializing Parameters
	#include "initializeParameters.H"							
	
	//------------------------------------------------------------------------------------------------------------------------------//
	
	//Opening files for writing the Number of Picard Iterations for every time-step in a CSV file
	std::ofstream file1;
	file1.open("PicardIterations.csv");
	
	//------------------------------------------------------------------------------------------------------------------------------//
	
	//Time-Loop
    while (runTime.loop())
    {
		#include "readTimeControls.H"
		
		Info << "deltaT = " <<  runTime.deltaT().value() << endl;
        
        Info << "\nTime = " << runTime.timeName() << endl;	
        
        //--------------------------------------------------------------------------------------------------------------------------//
        
		//Picard Iteration Loop
		for(label count = 1; count < NPmax + 1; count++)
		{
			#include "sorptionModel.H"
			
			//----------------------------------------------------------------------------------------------------------------------//
			
			#include "dpneModel.H"
			
			//----------------------------------------------------------------------------------------------------------------------//	
			
			//Calculating the Convergence Criterion
			#include "convergenceCriteria.H" 							
				
			//----------------------------------------------------------------------------------------------------------------------//
			
			//Termination criterion for Picard Iteration Loop
			reduce(count, maxOp<label>());
			if ((error < Pic_tol) && (count >= NPmin))
			{
				NP = count;
				Info << "\nError = " << error << endl;
				Info << "\nNo.of Picard Iterations = " << NP << endl;
				break;
			}
			else if (count == NPmax)
			{
				NP = count;
				Info << "\nConvergence failed!" << endl;
				Info << "\nError = " << error << endl;
				Info << "\nNo.of Picard Iterations = " << NP << endl;
				
				//Set Runtime to previous time-level
				runTime.setTime											
				(
					oldTime, oldTimeIndex
				);
				
				//Resetting current and previous time-step field values
				Ssl2 = Ssl2N;
				Sfs2 = Sfs2N;
				Sim2 = Sim2N;
		
				Csl = CslN;
				Cfs = CfsN;
				Cim = CimN;
			 
				Ssl2N = Ssl2Nm1;
				Sfs2N = Sfs2Nm1;
				Sim2N = Sim2Nm1;
		
				CslN = CslNm1;
				CfsN = CfsNm1;
				CimN = CimNm1;
				
				nMARK = 1;	
			}
			else
			{
				NP = count;
			}
	
			//----------------------------------------------------------------------------------------------------------------------//
			
			Ssl2M = Ssl2;
			Sfs2M = Sfs2;
			Sim2M = Sim2;
		
			CslM = Csl;
			CfsM = Cfs;
			CimM = Cim;
			
		} 																//End of Picard Iteration Loop
		
		//--------------------------------------------------------------------------------------------------------------------------//
		
		//Writing the Number of Picard Iterations
		if (nMARK != 1)
		{			
			file1 << runTime.timeName() << "," << NP << nl;					
		}
		
		//--------------------------------------------------------------------------------------------------------------------------//
																		
		runTime.write();
		
		oldTime = runTime.value();
		oldTimeIndex = runTime.timeIndex();
		
		Ssl2N = Ssl2;
		Sfs2N = Sfs2;
		Sim2N = Sim2;
		
		CslN = Csl;
		CfsN = Cfs;
		CimN = Cim;
		
		nMARK = 0;
		
		//Adjust time-step
		#include "setDeltaT.H"											
		
	} 																	//End of Time-Loop
	
	//------------------------------------------------------------------------------------------------------------------------------//
	
	file1.close();

	//------------------------------------------------------------------------------------------------------------------------------//
	
	std::clock_t endT= std::clock(); 									//End Time
	
	//Writing the Simulation Time
	scalar simTime;
	simTime = (endT - startT)/ (double) CLOCKS_PER_SEC;
	Info<< "\nCPU simulation time = " << simTime << nl << endl;
    
    Info<< "End\n" << endl;

    return 0;
}
