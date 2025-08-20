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
    Foam::createFields[dpneTransportFOAM]

Group
    dpneTransportFOAM

Description
    Dual Permeability Non-equilibrium (DPNE) Transport Model
/*------------------------------------------------------------------------------*/
Info<< "Reading CONCENTRATION IN SLOW REGION field Csl\n" << endl;

volScalarField Csl
(
    IOobject
    (
        "Csl",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::AUTO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading CONCENTRATION IN FAST REGION field Cfs\n" << endl;

volScalarField Cfs
(
    IOobject
    (
        "Cfs",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::AUTO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading CONCENTRATION IN IMMOBILE REGION field Cim\n" << endl;

volScalarField Cim
(
    IOobject
    (
        "Cim",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::AUTO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading SORPTION IN SLOW REGION field Ssl2\n" << endl;

volScalarField Ssl2
(
    IOobject
    (
        "Ssl2",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::AUTO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading SORPTION IN FAST REGION field Sfs2\n" << endl;

volScalarField Sfs2
(
    IOobject
    (
        "Sfs2",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::AUTO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading SORPTION IN IMMOBILE REGION field Sim2\n" << endl;

volScalarField Sim2
(
    IOobject
    (
        "Sim2",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::AUTO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading POROSITY IN SLOW REGION field thetaSL\n" << endl;

volScalarField thetaSL
(
    IOobject
    (
        "thetaSL",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading POROSITY IN FAST REGION field thetaFS\n" << endl;

volScalarField thetaFS
(
    IOobject
    (
        "thetaFS",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading POROSITY IN IMMOBILE REGION field thetaIM\n" << endl;

volScalarField thetaIM
(
    IOobject
    (
        "thetaIM",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading FRACTION OF AVAILABLE SORPTION SITES IN SLOW REGION field fSL\n" << endl;

volScalarField fSL
(
    IOobject
    (
        "fSL",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading FRACTION OF AVAILABLE SORPTION SITES IN FAST REGION field fFS\n" << endl;

volScalarField fFS
(
    IOobject
    (
        "fFS",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading FRACTION OF AVAILABLE SORPTION SITES IN IMMOBILE REGION field fIM\n" << endl;

volScalarField fIM
(
    IOobject
    (
        "fIM",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading INSTANTANEOUS SORPTION SITES IN SLOW REGION field F_sl\n" << endl;

volScalarField F_sl
(
    IOobject
    (
        "F_sl",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading INSTANTANEOUS SORPTION SITES IN FAST REGION field F_fs\n" << endl;

volScalarField F_fs
(
    IOobject
    (
        "F_fs",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading INSTANTANEOUS SORPTION SITES IN IMMOBILE REGION field F_im\n" << endl;

volScalarField F_im
(
    IOobject
    (
        "F_im",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading RATE LIMITED SORPTION COEFFICIENT IN SLOW REGION field kSL\n" << endl;

volScalarField kSL
(
    IOobject
    (
        "kSL",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading RATE LIMITED SORPTION COEFFICIENT IN FAST REGION field kFS\n" << endl;

volScalarField kFS
(
    IOobject
    (
        "kFS",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading RATE LIMITED SORPTION COEFFICIENT IN IMMOBILE REGION field kIM\n" << endl;

volScalarField kIM
(
    IOobject
    (
        "kIM",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading SORPTION COEFFICIENT IN SLOW REGION field K_sl\n" << endl;

volScalarField K_sl
(
    IOobject
    (
        "K_sl",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading SORPTION COEFFICIENT IN FAST REGION field K_fs\n" << endl;

volScalarField K_fs
(
    IOobject
    (
        "K_fs",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading SORPTION COEFFICIENT IN IMMOBILE REGION field K_im\n" << endl;

volScalarField K_im
(
    IOobject
    (
        "K_im",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Creating DARCY VELOCITY IN THE SLOW REGION field qSL\n" << endl;

volVectorField qSL
(
	IOobject
    (
		"qSL",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Creating DARCY VELOCITY IN THE FAST REGION field qFS\n" << endl;

volVectorField qFS
(
	IOobject
    (
		"qFS",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Creating SEEPAGE VELOCITY IN THE SLOW REGION field vSL\n" << endl;

volVectorField vSL
(
	IOobject
    (
		"vSL",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Creating SEEPAGE VELOCITY IN THE FAST REGION field vFS\n" << endl;

volVectorField vFS
(
	IOobject
    (
		"vFS",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading MASS TRANSFER COEFFICIENT BETWEEN FAST & SLOW REGION field omegaSF\n" << endl;

volScalarField omegaSF
(
    IOobject
    (
        "omegaSF",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading MASS TRANSFER COEFFICIENT BETWEEN SLOW & IMMOBILE REGION field omegaIS\n" << endl;

volScalarField omegaIS
(
    IOobject
    (
        "omegaIS",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading DISPERSION COEFFICIENT IN SLOW REGION field Dsl\n" << endl;

volTensorField Dsl
(
    IOobject
    (
        "Dsl",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::AUTO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading DISPERSION COEFFICIENT IN FAST REGION field Dfs\n" << endl;

volTensorField Dfs
(
    IOobject
    (
        "Dfs",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::AUTO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading BULK DENSITY OF POROUS MEDIA field rhoB\n" << endl;

volScalarField rhoB
(
    IOobject
    (
        "rhoB",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading LONGITUDINAL DISPERSIVITY OF POROUS MEDIA field alphaL\n" << endl;

volScalarField alphaL
(
    IOobject
    (
        "alphaL",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::AUTO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
Info<< "Reading TRANSVERSE DISPERSIVITY OF POROUS MEDIA field alphaT\n" << endl;

volScalarField alphaT
(
    IOobject
    (
        "alphaT",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::AUTO_WRITE
    ),
    mesh
);
/*------------------------------------------------------------------------------*/
// Reads user-defined data from picardDict and richardDict in system directory

IOdictionary picardDict
(
	IOobject
    (
		"picardDict",
		runTime.system(),
		mesh,
		IOobject::MUST_READ,
		IOobject::NO_WRITE
    )
);

IOdictionary modelDict
(
	IOobject
    (
		"modelDict",
		runTime.system(),
		mesh,
		IOobject::MUST_READ,
		IOobject::NO_WRITE
    )
);
/*------------------------------------------------------------------------------*/

