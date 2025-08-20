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
    Foam::initializeParameters[dpneTransportFOAM]

Group
    dpneTransportFOAM

Description
    Initializes the DPNE model parameters.
\*-----------------------------------------------------------------------*/
dimensionedScalar hU("hU", dimensionSet(0,1,0,0,0,0,0), scalar(1));
dimensionedScalar vU("vU", dimensionSet(0,1,-1,0,0,0,0), scalar(1));
dimensionedScalar CU("CU", dimensionSet(1,-3,0,0,0,0,0), scalar(1));
dimensionedScalar SU("SU", dimensionSet(0,0,0,0,0,0,0), scalar(1));

//Calculation of alpha
if (alphaFunction.match("linear"))
{
	Info << "Linear Alpha Model" << endl; 
	alphaL = k_alpha*(mesh.C().component(0));
}
else if (alphaFunction.match("exponential"))
{
	Info << "Exponential Alpha Model" << endl;
	alphaL = a1*(1.0 - Foam::exp(-b1*(mesh.C().component(0)/hU)))*hU;
}
else if (alphaFunction.match("asymptotic"))
{
	Info << "Asymptotic Alpha Model" << endl;
	alphaL = A_sym*(1.0 - (B_sym/(B_sym + (mesh.C().component(0)/hU))))*hU;
}
else
{
	Info << "Constant Alpha Model" << endl;
}

volScalarField qSL_mag = mag(qSL);
volScalarField qFS_mag = mag(qFS);
scalar qSL_min = gMin(qSL_mag.internalField()); 
scalar qFS_min = gMin(qFS_mag.internalField());

//Slow Region
volScalarField Asl = thetaSL + fSL*F_sl*rhoB*K_sl;
if ((qSL_min > 0.0) && (qFS_min > 0.0))
{
	vSL = qSL/thetaSL;
}
else
{
	vSL = qSL/(thetaSL + thetaFS + thetaIM);
}
Dsl = ((alphaT*mag(vSL))*I) + (((alphaL - alphaT)/(mag(vSL) + (1.0 - pos(mag(vSL)))*vU))*(vSL * vSL));

//Fast Region
volScalarField Afs = thetaFS + fFS*F_fs*rhoB*K_fs;
if ((qSL_min > 0.0) && (qFS_min > 0.0))
{
	vFS = qFS/thetaFS;
}
else
{
	vFS = qFS/(thetaSL + thetaFS + thetaIM);
}
Dfs = ((alphaT*mag(vFS))*I) + (((alphaL - alphaT)/(mag(vFS) + (1.0 - pos(mag(vFS)))*vU))*(vFS * vFS));

//Immobile Region
volScalarField Aim = thetaIM + fIM*F_im*rhoB*K_im;
