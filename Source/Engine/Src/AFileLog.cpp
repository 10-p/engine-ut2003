/*=============================================================================
	AFileLog.cpp: Unreal Tournament 2003 mod author logging
	Copyright 1997-2002 Epic Games, Inc. All Rights Reserved.

	Revision history:
		* Created by Joe Wilcox
=============================================================================*/

#include "EnginePrivate.h"

/*-----------------------------------------------------------------------------
	Stat Log Implementation.
-----------------------------------------------------------------------------*/

IMPLEMENT_CLASS(AFileLog);

void AFileLog::execOpenLog( FFrame& Stack, RESULT_DECL )
{
	guard(AFileLog::execOpenLog);

	P_GET_STR(FName);
	P_FINISH;

	// Strip all pathing characters from the name

	for (INT i=0;i<appStrlen(*FName);i++)
	{
		if ( (*FName)[i]=='\\' || (*FName)[i]=='.')
			( (TCHAR*) (*FName) )[i] = '_';
	}

	FName = appScriptFilename( *FName );
	FName+=TEXT(".txt");

	LogFileName = FName;

	debugf(TEXT("Opening user log %s"),*LogFileName);

	LogAr = (PTRINT) GFileManager->CreateFileWriter( *LogFileName, FILEWRITE_EvenIfReadOnly + FILEWRITE_Append );
	unguardexec;
}

void AFileLog::execCloseLog( FFrame& Stack, RESULT_DECL )
{
	guard(AFileLog::execCloseLog);
	P_FINISH;

	if( LogAr )
		delete (FArchive*)LogAr;
	LogAr = 0;
	unguardexec;
}


void AFileLog::execLogf( FFrame& Stack, RESULT_DECL )
{
	guard(AFileLog::execLogf);
	P_GET_STR(Data);
	P_FINISH;

	if( !LogAr )
		return;

	FString LogString = Data + TEXT("\r\n");
	
	ANSICHAR AnsiStr[1024];

	// In pieces: a line may be longer than the buffer.
	INT i, Count=0;
	for( i=0; i<LogString.Len(); i++ )
	{
		AnsiStr[Count++] = ToAnsi((*LogString)[i] );
		if( Count==ARRAY_COUNT(AnsiStr) || i==LogString.Len()-1 )
		{
			((FArchive*)LogAr)->Serialize( AnsiStr, Count );
			Count = 0;
		}
	}

	unguardexec;
}
