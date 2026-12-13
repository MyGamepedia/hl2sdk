//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: 
//
// $Workfile:     $
// $Date:         $
// $NoKeywords: $
//=============================================================================//
#if !defined( ICLIENTENTITYLIST_H )
#define ICLIENTENTITYLIST_H

#ifdef _WIN32
#pragma once
#endif

#include "interface.h"

class IClientEntity;
class ClientClass;
class IClientNetworkable;
class CBaseHandle;
class IClientUnknown;

// Shared by engine.dll and client.dll. Keep the Win32 entry stride at 8 bytes.
struct EntityCacheInfo_t
{
	IClientNetworkable *m_pNetworkable;
	unsigned short m_BaseEntitiesIndex; // Index in the client's base entity list.
	unsigned short m_bDormant;          // Cached PVS state for networked entities.
};


//-----------------------------------------------------------------------------
// Purpose: Exposes IClientEntity's to engine
//-----------------------------------------------------------------------------
abstract_class IClientEntityList
{
public:
	// Get IClientNetworkable interface for specified entity
	virtual IClientNetworkable*	GetClientNetworkable( int entnum ) = 0;
	virtual IClientNetworkable*	GetClientNetworkableFromHandle( CBaseHandle hEnt ) = 0;
	virtual IClientUnknown*		GetClientUnknownFromHandle( CBaseHandle hEnt ) = 0;

	// Resolve an entity by index or by a handle with a matching serial number.
	virtual IClientEntity*		GetClientEntity( int entnum ) = 0;
	virtual IClientEntity*		GetClientEntityFromHandle( CBaseHandle hEnt ) = 0;

	// Include entities marked FCAP_SAVE_NON_NETWORKABLE when requested.
	virtual int					NumberOfEntities( bool bIncludeNonNetworkable ) = 0;

	// Highest occupied networked index, or -1 if none.
	virtual int					GetHighestEntityIndex( void ) = 0;

	// Networked slot limit, independent of the current count.
	virtual void				SetMaxEntities( int maxents ) = 0;
	virtual int					GetMaxEntities( ) = 0;

	// Borrowed cache indexed by networked entity number. Check m_pNetworkable first.
	virtual EntityCacheInfo_t	*GetClientNetworkableArray() = 0;
};

extern IClientEntityList *entitylist;

#define VCLIENTENTITYLIST_INTERFACE_VERSION	"VClientEntityList003"

#endif // ICLIENTENTITYLIST_H
