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
    Foam::sorptionModel[dpneTransportFOAM]

Group
    dpneTransportFOAM

Description
    Solves the rate-limited sorption equations.
\*-----------------------------------------------------------------------*/
//Slow Region
Ssl2.oldTime() = Ssl2N;

fvScalarMatrix Ssl2_Eqn
(
	fvm::ddt(Ssl2)
	==
	kSL*((1.0 - F_sl)*K_sl*Csl - Ssl2)
);
				
Ssl2_Eqn.relax();
Ssl2_Eqn.solve();
Ssl2 = max(1e-8*SU, Ssl2);

/*-----------------------------------------------------------------------*/
//Fast Region
Sfs2.oldTime() = Sfs2N;

fvScalarMatrix Sfs2_Eqn
(
	fvm::ddt(Sfs2)
	==
	kFS*((1.0 - F_fs)*K_fs*Cfs - Sfs2)
);
				
Sfs2_Eqn.relax();
Sfs2_Eqn.solve();
Sfs2 = max(1e-8*SU, Sfs2);

/*-----------------------------------------------------------------------*/
//Immobile Region
Sim2.oldTime() = Sim2N;

fvScalarMatrix Sim2_Eqn
(
	fvm::ddt(Sim2)
	==
	kIM*((1.0 - F_im)*K_im*Cim - Sim2)
);
				
Sim2_Eqn.relax();
Sim2_Eqn.solve();
Sim2 = max(1e-8*SU, Sim2);
/*-----------------------------------------------------------------------*/
