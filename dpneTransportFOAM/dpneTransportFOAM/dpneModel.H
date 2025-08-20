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
    Foam::dpneModel[dpneTransportFOAM]

Group
    dpneTransportFOAM

Description
    Solves the DPNE transport equations.
\*-----------------------------------------------------------------------*/
//Immobile Region
Cim.oldTime() = CimN;

fvScalarMatrix Cim_Eqn
(
	Aim*fvm::ddt(Cim)
	==
	omegaIS*(Csl - Cim)
	-
	fIM*rhoB*((Sim2 - Sim2N)/runTime.deltaT())
);
				
Cim_Eqn.relax();
Cim_Eqn.solve();
Cim = max(1e-8*CU, Cim);

/*-----------------------------------------------------------------------*/
//Fast Region
Cfs.oldTime() = CfsN;

fvScalarMatrix Cfs_Eqn
(
	Afs*fvm::ddt(Cfs)
	==
	fvm::laplacian(thetaFS*Dfs,Cfs)
	-
	(qFS & fvc::grad(Cfs))
	-
	omegaSF*(Cfs - Csl)
	-
	fFS*rhoB*((Sfs2 - Sfs2N)/runTime.deltaT())
);
				
Cfs_Eqn.relax();
Cfs_Eqn.solve();
Cfs = max(1e-8*CU, Cfs);

/*-----------------------------------------------------------------------*/
//Slow Region
Csl.oldTime() = CslN;
				
fvScalarMatrix Csl_Eqn
(
	Asl*fvm::ddt(Csl)
	==
	fvm::laplacian(thetaSL*Dsl,Csl)
	-
	(qSL & fvc::grad(Csl))
	-
	omegaSF*(Csl - Cfs)
	-
	omegaIS*(Csl - Cim)
	-
	fSL*rhoB*((Ssl2 - Ssl2N)/runTime.deltaT())
);
				
Csl_Eqn.relax();
Csl_Eqn.solve();
Csl = max(1e-8*CU, Csl);

/*-----------------------------------------------------------------------*/
