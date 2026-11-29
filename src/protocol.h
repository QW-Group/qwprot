/*
Copyright (C) 1996-1997 Id Software, Inc.

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/
// protocol.h -- communications protocols
#ifndef __PROTOCOL_H__
#define __PROTOCOL_H__

#define	PROTOCOL_VERSION	28

//=========================================

// fte protocol extensions.
#define PROTOCOL_VERSION_FTE    (('F'<<0) + ('T'<<8) + ('E'<<16) + ('X' << 24)) //fte extensions.
#define PROTOCOL_VERSION_FTE2   (('F'<<0) + ('T'<<8) + ('E'<<16) + ('2' << 24)) //fte extensions.
#define PROTOCOL_VERSION_MVD1   (('M'<<0) + ('V'<<8) + ('D'<<16) + ('1' << 24)) //mvdsv extensions

#ifdef PROTOCOL_VERSION_FTE 
//# define FTE_PEXT_SCALE			0x00000002	// .scale support, not enabled by default,
//												// define it from the build to use it.
# define FTE_PEXT_TRANS				0x00000008	// .alpha support
# define FTE_PEXT_ACCURATETIMINGS	0x00000040	// svc_updatestatlong STAT_TIME (msecs) every server frame,
												// not just every few seconds as with Z_EXT_SERVERTIME
# define FTE_PEXT_SOUNDDBL			0x00000080	// extended dynamic/static sound indices and soundlist cursors
# define FTE_PEXT_HLBSP				0x00000200	// stops fte servers from complaining
# define FTE_PEXT_TE_BULLET			0x00000400	// FTE QW temporary effects 14, 15 and 17-21
# define FTE_PEXT_MODELDBL			0x00001000  //
# define FTE_PEXT_ENTITYDBL			0x00002000	// max of 1024 ents instead of 512
# define FTE_PEXT_ENTITYDBL2		0x00004000	// max of 1024 ents instead of 512
# define FTE_PEXT_FLOATCOORDS		0x00008000	// supports floating point origins.
# define FTE_PEXT_SPAWNSTATIC2		0x00400000	// Sends an entity delta instead of a baseline.
# define FTE_PEXT_COLOURMOD			0x00080000	// Sends three bytes of color modification for an entity
# define FTE_PEXT_256PACKETENTITIES	0x01000000	// Client can recieve 256 packet entities.
# define FTE_PEXT_CHUNKEDDOWNLOADS	0x20000000	// alternate file download method. Hopefully it'll give
												// quadroupled download speed, especially on higher pings.
# define FTE_PEXT_CSQC				0x40000000	//csqc additions
# define FTE_PEXT_DPFLAGS			0x80000000	//extra flags for viewmodel/externalmodel and possible other persistant style flags.
#endif // PROTOCOL_VERSION_FTE

#ifdef PROTOCOL_VERSION_FTE2
# define FTE_PEXT2_REPLACEMENTDELTAS	0x00000008	// FTE persistent entity/player deltas
# if defined(WITH_SPEEX) || defined(WITH_VOICECHAT)
#  ifdef USE_SDL_VOICE
#    undef USE_SDL_VOICE
#  endif // USE_SDL_VOICE
#  define FTE_PEXT2_VOICECHAT			0x00000002
# endif // WITH_SPEEX || WITH_VOICECHAT
#endif // PROTOCOL_VERSION_FTE2

#ifdef PROTOCOL_VERSION_MVD1
# define MVD_PEXT1_FLOATCOORDS       (1 <<  0) // FTE_PEXT_FLOATCOORDS but for entity/player coords only
# define MVD_PEXT1_HIGHLAGTELEPORT   (1 <<  1) // Adjust movement direction for frames following teleport
//# define MVD_PEXT1_SERVERSIDEWEAPON  (1 <<  2) // Server-side weapon selection. Can be defined in a project Makefile
# define MVD_PEXT1_DEBUG_WEAPON      (1 <<  3) // Send weapon-choice explanation to server for logging
# define MVD_PEXT1_DEBUG_ANTILAG     (1 <<  4) // Send predicted positions to server (compare to antilagged positions)
# define MVD_PEXT1_HIDDEN_MESSAGES   (1 <<  5) // dem_multiple(0) packets are in format (<length> <type-id>+ <packet-data>)*
//# define MVD_PEXT1_SERVERSIDEWEAPON2 (1 <<  6) // Server-side weapon selection supports clc_mvd_weapon_full_impulse.
												 // Can be defined in a project Makefile
// # define	MVD_PEXT1_WEAPONPREDICTION	(1 <<  7) // Weapon prediction
// # define	MVD_PEXT1_SIMPLEPROJECTILE	(1 <<  8) // Simple projectiles

# if defined(MVD_PEXT1_DEBUG_ANTILAG) || defined(MVD_PEXT1_DEBUG_WEAPON)
#  define MVD_PEXT1_DEBUG
#  define MVD_PEXT1_ANTILAG_CLIENTPOS	128 // flag set on the playernum if the client positions are also included
#  define clc_mvd_debug					201
#  define clc_mvd_debug_type_antilag		1
#  define clc_mvd_debug_type_weapon		2
# endif // defined(MVD_PEXT1_DEBUG_ANTILAG) || defined(MVD_PEXT1_DEBUG_WEAPON)

# define MVD_PEXT1_INCLUDEINMVD      (MVD_PEXT1_HIDDEN_MESSAGES)

#endif // PROTOCOL_VERSION_MVD1

//=========================================

// ZQuake protocol extensions (*z_ext serverinfo key)
#define Z_EXT_PM_TYPE		(1<<0)	// basic PM_TYPE functionality (reliable jump_held)
#define Z_EXT_PM_TYPE_NEW	(1<<1)	// adds PM_FLY, PM_SPECTATOR
#define Z_EXT_VIEWHEIGHT	(1<<2)	// STAT_VIEWHEIGHT
#define Z_EXT_SERVERTIME	(1<<3)	// STAT_TIME
#define Z_EXT_PITCHLIMITS	(1<<4)	// serverinfo maxpitch & minpitch
#define Z_EXT_JOIN_OBSERVE	(1<<5)	// server: "join" and "observe" commands are supported
									// client: on-the-fly spectator <-> player switching supported
#define Z_EXT_PF_ONGROUND	(1<<6)	// server: PF_ONGROUND is valid for all svc_playerinfo
#define Z_EXT_VWEP			(1<<7)	// ZQ_VWEP extension
#define Z_EXT_PF_SOLID		(1<<8)

// what our client supports
#define CLIENT_EXTENSIONS ( \
		Z_EXT_PM_TYPE | \
		Z_EXT_PM_TYPE_NEW | \
		Z_EXT_VIEWHEIGHT | \
		Z_EXT_SERVERTIME | \
		Z_EXT_PITCHLIMITS | \
		Z_EXT_JOIN_OBSERVE | \
		Z_EXT_PF_ONGROUND | \
		Z_EXT_VWEP | \
		Z_EXT_PF_SOLID \
)

// what our server supports
#define SERVER_EXTENSIONS ( \
		Z_EXT_PM_TYPE | \
		Z_EXT_PM_TYPE_NEW | \
		Z_EXT_VIEWHEIGHT | \
		Z_EXT_SERVERTIME | \
		Z_EXT_PITCHLIMITS | \
		Z_EXT_JOIN_OBSERVE | \
		Z_EXT_PF_ONGROUND | \
		Z_EXT_VWEP | \
		Z_EXT_PF_SOLID \
)

//=========================================

#define PORT_MASTER		27000
#define	PORT_CLIENT		27001
#define PORT_SERVER		27500
#define PORT_QUAKETV	27900

//=========================================

// out of band message id bytes

// M = master, S = server, C = client, A = any
// the second character will always be \n if the message isn't a single byte long (?? not true anymore?)

#define	S2C_CHALLENGE		'c'
#define	S2C_CONNECTION		'j'
#define	A2A_PING			'k'	// respond with an A2A_ACK
#define	A2A_ACK				'l'	// general acknowledgement without info
#define	A2A_NACK			'm'	// [+ comment] general failure
#define A2A_ECHO			'e' // for echoing
#define	A2C_PRINT			'n'	// print a message on client

#define	S2M_HEARTBEAT		'a'	// + serverinfo + userlist + fraglist
#define	A2C_CLIENT_COMMAND	'B'	// + command line
#define	S2M_SHUTDOWN		'C'


//==================
// note that there are some defs.qc that mirror to these numbers
// also related to svc_strings[] in cl_parse
//==================

// server to client
#define	svc_bad					0
#define	svc_nop					1
#define	svc_disconnect			2
#define	svc_updatestat			3		// [byte] [byte]
#define	nq_svc_version			4		// [long] server version
#define	nq_svc_setview			5		// [short] entity number
#define	svc_sound				6		// <see code>
#define	nq_svc_time				7		// [float] server time
#define	svc_print				8		// [byte] id [string] null terminated string
#define	svc_stufftext			9		// [string] stuffed into client's console buffer
										// the string should be \n terminated
#define	svc_setangle			10		// [angle3] set the view angle to this absolute value

#define	svc_serverdata			11		// [long] protocol ...
#define	svc_lightstyle			12		// [byte] [string]
#define	nq_svc_updatename		13		// [byte] [string]
#define	svc_updatefrags			14		// [byte] [short]
#define	nq_svc_clientdata		15		// <shortbits + data>
#define	svc_stopsound			16		// <see code>
#define	nq_svc_updatecolors		17		// [byte] [byte] [byte]
#define	nq_svc_particle			18		// [vec3] <variable>
#define	svc_damage				19

#define	svc_spawnstatic			20
#define	svc_fte_spawnstatic2	21		// @!@!@!
#define	svc_spawnbaseline		22

#define	svc_temp_entity			23		// variable
#define	svc_setpause			24		// [byte] on / off
#define nq_svc_signonnum		25		// [byte]  used for the signon sequence

#define	svc_centerprint			26		// [string] to put in center of the screen

#define	svc_killedmonster		27
#define	svc_foundsecret			28

#define	svc_spawnstaticsound	29		// [coord3] [byte] samp [byte] vol [byte] aten

#define	svc_intermission		30		// [vec3_t] origin [vec3_t] angle
#define	svc_finale				31		// [string] text

#define	svc_cdtrack				32		// [byte] track
#define svc_sellscreen			33

#define nq_svc_cutscene			34		// same as svc_smallkick

#define	svc_smallkick			34		// set client punchangle to 2
#define	svc_bigkick				35		// set client punchangle to 4

#define	svc_updateping			36		// [byte] [short]
#define	svc_updateentertime		37		// [byte] [float]

#define	svc_updatestatlong		38		// [byte] [long]

#define	svc_muzzleflash			39		// [short] entity

#define	svc_updateuserinfo		40		// [byte] slot [long] uid
										// [string] userinfo

#define	svc_download			41		// [short] size [size bytes]
#define	svc_playerinfo			42		// variable
#define	svc_nails				43		// [byte] num [48 bits] xyzpy 12 12 12 4 8 
#define	svc_chokecount			44		// [byte] packets choked
#define	svc_modellist			45		// [strings]
#define	svc_soundlist			46		// [strings]
#define	svc_packetentities		47		// [...]
#define	svc_deltapacketentities	48		// [...]
#define svc_maxspeed			49		// maxspeed change, for prediction
#define svc_entgravity			50		// gravity change, for prediction
#define svc_setinfo				51		// setinfo on a client
#define svc_serverinfo			52		// serverinfo
#define svc_updatepl			53		// [byte] [byte]
#define svc_nails2				54		// [byte] num [52 bits] nxyzpy 8 12 12 12 4 8
										// mvdsv extended svcs (for mvd playback)
#ifdef FTE_PEXT_SOUNDDBL
# define svc_fte_soundextended	55	// [byte flags] [optional volume/attenuation] [short entity/channel] [byte/short sound] [coords]
# define svc_fte_soundlistshort	56	// [short cursor] [strings] [byte 0] [byte continuation]
# define svc_fte_spawnstaticsound2 94	// [byte flags] [coord3] [byte/short sound] [byte volume] [byte attenuation]
#endif // FTE_PEXT_SOUNDDBL
#ifdef FTE_PEXT_MODELDBL
# define	svc_fte_modellistshort	60	// [strings]
#endif // FTE_PEXT_MODELDBL

#define svc_fte_spawnbaseline2	66

// FTE servers send these to QuakeWorld clients without negotiation.
#define svc_fte_effect			74	// [coord3] org [byte] modelindex [byte] startframe [byte] framecount [byte] framerate
#define svc_fte_effect2			75	// [coord3] org [short] modelindex [short] startframe [byte] framecount [byte] framerate
#define svc_fte_precache		77	// [short] index | FTEPC_* type [string] name, a late precache
#define svc_fte_trailparticles	80	// [short] entity [short] effect [coord3] start [coord3] end
#define svc_fte_pointparticles	81	// [short] effect [coord3] org [coord3] velocity [short] count
#define svc_fte_pointparticles1	82	// [short] effect [coord3] org, with no velocity and a count of 1
#define svc_fte_temp_entity_sized	91	// svc_temp_entity with a short length prefix (sv_csqcdebug)

// svc_fte_precache index types; the low 14 bits are the index.
#define FTEPC_TYPE				0xc000
#define FTEPC_MODEL				0x0000
#define FTEPC_SOUND				0x8000
#define FTEPC_PARTICLE			0x4000
#define FTEPC_UNUSED			0xc000

#ifdef FTE_PEXT_CSQC
#define svc_fte_csqcentities	76
#define svc_fte_updatestatstring	78	// [byte statnum] [string]
#define svc_fte_updatestatfloat	79	// [byte statnum] [float]
#define svc_fte_cgamepacket		83	// ssqc->csqc game packets, only via multicast
#define svc_fte_cgamepacket_sized	90	// svc_fte_cgamepacket with a short length prefix (sv_csqcdebug)
#define svc_fte_csqcentities_sized	92	// as svc_fte_csqcentities, with a length prefix per update (sv_csqcdebug)
#endif
#define svc_qizmovoice			83

#ifdef FTE_PEXT2_VOICECHAT
# define svc_fte_voicechat		84
#endif // FTE_PEXT2_VOICECHAT

#ifdef FTE_PEXT2_REPLACEMENTDELTAS
# define svc_fte_updateentities	86	// [float time] [RD entity records] [short 0]
#endif

#ifdef MVD_PEXT1_SIMPLEPROJECTILE
# define	svc_packetsprojectiles		100		// [...]
# define	svc_deltapacketsprojectiles	101		// [...]
#endif // MVD_PEXT1_SIMPLEPROJECTILE

//==============================================

// client to server
#define	clc_bad			0
#define	clc_nop 		1
//define	clc_doublemove	2
#define	clc_move		3		// [[usercmd_t]
#define	clc_stringcmd	4		// [string] message
#define	clc_delta		5		// [byte] sequence number, requests delta compression of message
#define clc_tmove		6		// teleport request, spectator only
#define clc_upload		7		// teleport request, spectator only

#ifdef MVD_PEXT1_SIMPLEPROJECTILE
# define clc_ackframe	50
#endif // MVD_PEXT1_SIMPLEPROJECTILE

#ifdef FTE_PEXT_CSQC
#define clcfte_qcrequest	81	// CSQC sendevent (client -> server)
#endif

#ifdef FTE_PEXT2_VOICECHAT
#define clc_voicechat	83		// FTE voice chat.
#endif // FTE_PEXT2_VOICECHAT

#ifdef MVD_PEXT1_SERVERSIDEWEAPON
#define clc_mvd_weapon 200		// server-side weapon selection
#endif // MVD_PEXT1_SERVERSIDEWEAPON

// these are used in mvd parsing of debug info, even if client doesn't support protocol itself
// selection options
#define clc_mvd_weapon_mode_presel		1	// preselect (don't send impulses until -attack/+attack)
#define clc_mvd_weapon_mode_iffiring	2	// don't wait for -attack before pre-selecting weapon
#define clc_mvd_weapon_forget_ranking	4	// forget priority list after initial selection (requires extra byte for age)

// hide options
#define clc_mvd_weapon_hide_axe			8	// on subsequent -attack, hide weapon and switch to axe
#define clc_mvd_weapon_hide_sg			16	// on subsequent -attack, hide weapon and switch to sg
#define clc_mvd_weapon_reset_on_death	32	// on death, go back to 2 1
#define clc_mvd_weapon_switching		64	// if not set, disable all server-side weapon switching

// others
#define clc_mvd_weapon_full_impulse		128	// if set, each weapon set as a byte, rather than packing two into one

//==============================================

// playerinfo flags from server
// playerinfo always sends: playernum, flags, origin[] and framenumber
#define	PF_MSEC			(1 << 0)
#define	PF_COMMAND		(1 << 1)
#define	PF_VELOCITY1	(1 << 2)
#define	PF_VELOCITY2	(1 << 3)
#define	PF_VELOCITY3	(1 << 4)
#define	PF_MODEL		(1 << 5)
#define	PF_SKINNUM		(1 << 6)
#define	PF_EFFECTS		(1 << 7)
#define	PF_WEAPONFRAME	(1 << 8)		// only sent for view player
#define	PF_DEAD			(1 << 9)		// don't block movement any more
#define	PF_GIB			(1 << 10)		// offset the view height differently
// bits 11..13 are player move type bits (ZQuake extension)
#define PF_PMC_SHIFT	11
#define	PF_PMC_MASK		7
#ifdef FTE_PEXT_TRANS
#define	PF_ONGROUND		(1<<22)			// ZQuake extension, 14 offset to extra playerflags
#define	PF_SOLID		(1<<23)			// ZQuake extension, 15 offset to extra playerflags
#else
#define	PF_ONGROUND		(1<<14)			// ZQuake extension
#define	PF_SOLID		(1<<15)			// ZQuake extension
#endif

// encoded player move types
#define PMC_NORMAL				0		// normal ground movement
#define PMC_NORMAL_JUMP_HELD	1		// normal ground novement + jump_held
#define PMC_OLD_SPECTATOR		2		// fly through walls (QW compatibility mode)
#define PMC_SPECTATOR			3		// fly through walls
#define PMC_FLY					4		// fly, bump into walls
#define PMC_NONE				5		// can't move (client had better lerp the origin...)
#define PMC_LOCK				6		// server controls view angles
#define PMC_EXTRA3				7		// future extension

//==============================================

// if the high bit of the client to server byte is set, the low bits are
// client move cmd bits
// ms and angle2 are always sent, the others are optional
#define	CM_ANGLE1	(1 << 0)
#define	CM_ANGLE3	(1 << 1)
#define	CM_FORWARD	(1 << 2)
#define	CM_SIDE		(1 << 3)
#define	CM_UP		(1 << 4)
#define	CM_BUTTONS	(1 << 5)
#define	CM_IMPULSE	(1 << 6)
#define	CM_ANGLE2	(1 << 7)

//==============================================

// Player flags in mvd demos.
// Should be in server.h but unfortunately shared with cl_demo.c.
#define DF_ORIGIN		1
#define DF_ANGLES		(1 << 3)
#define DF_EFFECTS		(1 << 6)
#define DF_SKINNUM		(1 << 7)
#define DF_DEAD			(1 << 8)
#define DF_GIB			(1 << 9)
#define DF_WEAPONFRAME	(1 << 10)
#define DF_MODEL		(1 << 11)

//==============================================

// the first 16 bits of a packetentities update holds 9 bits of entity number and 7 bits of flags
// of entity number and 7 bits of flags
#define	U_ORIGIN1	(1 << 9)
#define	U_ORIGIN2	(1 << 10)
#define	U_ORIGIN3	(1 << 11)
#define	U_ANGLE2	(1 << 12)
#define	U_FRAME		(1 << 13)
#define	U_REMOVE	(1 << 14)	// REMOVE this entity, don't add it
#define	U_MOREBITS	(1 << 15)

// if MOREBITS is set, these additional flags are read in next
#define	U_ANGLE1	(1 << 0)
#define	U_ANGLE3	(1 << 1)
#define	U_MODEL		(1 << 2)
#define	U_COLORMAP	(1 << 3)
#define	U_SKIN		(1 << 4)
#define	U_EFFECTS	(1 << 5)
#define	U_SOLID		(1 << 6)	// the entity should be solid for prediction

#define	U_CHECKMOREBITS	((1<<9) - 1) /* MVDSV compatibility */

//fte extensions
#ifdef PROTOCOL_VERSION_FTE
# define U_FTE_EVENMORE	(1<<7)		//extension info follows
# ifdef FTE_PEXT_SCALE
#  define U_FTE_SCALE		(1<<0)	//scaler of alias models
#  define PF_SCALE		(1<<16)	//extra playerflags byte, scale*50 follows
# endif // FTE_PEXT_SCALE
# ifdef FTE_PEXT_TRANS
#  define U_FTE_TRANS		(1<<1)	//transparency value
#  define	PF_EXTRA_PFS	(1<<15)	//TRANS/SCALE require extra playerflags
#  define	PF_TRANS_Z		(1<<17)
# endif // FTE_PEXT_TRANS
# ifdef FTE_PEXT_FATNESS
#  define U_FTE_FATNESS		(1<<2)	//byte describing how fat an alias model should be.
									//moves verticies along normals
									// Useful for vacuum chambers...
# endif // FTE_PEXT_FATNESS
# ifdef FTE_PEXT_COLOURMOD
# define PF_COLOURMOD	(1<<19)
# endif // FTE_PEXT_COLOURMOD
# ifdef FTE_PEXT_MODELDBL
#  define U_FTE_MODELDBL	(1<<3)		//extra bit for modelindexes
# endif // FTE_PEXT_MODELDBL
# define U_FTE_UNUSED1	(1<<4)
# ifdef FTE_PEXT_ENTITYDBL
#  define U_FTE_ENTITYDBL	(1<<5)		//use an extra byte for origin parts, cos one of them is off
# endif // FTE_PEXT_ENTITYDBL
# ifdef FTE_PEXT_ENTITYDBL2
#  define U_FTE_ENTITYDBL2 (1<<6)		//use an extra byte for origin parts, cos one of them is off
# endif // FTE_PEXT_ENTITYDBL2
# define U_FTE_YETMORE	(1<<7)		//even more extension info stuff.
# define U_FTE_DRAWFLAGS	(1<<8)		//use an extra qbyte for origin parts, cos one of them is off
# define U_FTE_ABSLIGHT	(1<<9)		//Force a lightlevel
# ifdef FTE_PEXT_COLOURMOD
# define U_FTE_COLOURMOD (1<<10)		//rgb
# endif // FTE_PEXT_COLOURMOD
#ifdef FTE_PEXT_DPFLAGS
# define U_FTE_DPFLAGS (1<<11)
#endif // FTE_PEXT_DPFLAGS
#ifdef FTE_PEXT_SETATTACHMENT
# define U_FTE_TAGINFO (1<<12)
#endif // FTE_PEXT_SETATTACHMENT
#ifdef FTE_PEXT_DPFLAGS
# define U_FTE_LIGHT (1<<13)
# define U_FTE_EFFECTS16	(1<<14)
#endif // FTE_PEXT_DPFLAGS
# define U_FTE_FARMORE (1<<15)
#endif // PROTOCOL_VERSION_FTE

//==============================================

// a sound with no channel is a local only sound
// the sound field has bits 0-2: channel, 3-12: entity
#define	SND_VOLUME		(1 << 15)		// a byte
#define	SND_ATTENUATION	(1 << 14)		// a byte

// svc_fte_soundextended uses a separate flags byte, not QW's packed flags.
#ifdef FTE_PEXT_SOUNDDBL
# define NQSND_VOLUME				(1 << 0)		// a byte
# define NQSND_ATTENUATION			(1 << 1)		// a byte
# define FTESND_MOREFLAGS			(1 << 2)		// FTE prefix-length integer of flags above bit 7
# define NQSND_LARGEENTITY			(1 << 3)		// separate entity reference and channel byte
# define NQSND_LARGESOUND			(1 << 4)		// sound index is a short instead of a byte
// Additional FTE sound controls used with replacement deltas in QW.
# define FTESND_TIMEOFS				(1 << 6)		// signed short, milliseconds
# define FTESND_PITCHADJ			(1 << 7)		// byte, speed percent
# define FTESND_VELOCITY			(1 << 8)		// three shorts, velocity * 8
# define FTESND_FORCELOOP			(1 << 9)		// force looping
# define FTESND_NOSPACIALISE		(1 << 10)		// disable stereo positioning
# define FTESND_NOREVERB			(1 << 13)		// disable reverb
# define FTESND_FOLLOW				(1 << 14)		// follow the owning entity
# define FTESND_NOREPLACE			(1 << 15)		// keep an already playing entity channel
// svc_fte_spawnstaticsound2 flags; all other bits are reserved.
# define STATIC_SOUND_LARGEINDEX	(1 << 0)		// unsigned short sound index instead of a byte
#endif

#define DEFAULT_SOUND_PACKET_VOLUME			255
#define DEFAULT_SOUND_PACKET_ATTENUATION	1.0

//==============================================

// svc_print messages have an id, so messages can be filtered
#define	PRINT_LOW			0
#define	PRINT_MEDIUM		1
#define	PRINT_HIGH			2
#define	PRINT_CHAT			3	// also go to chat buffer

//==============================================

// temp entity events
#define	TE_SPIKE			0
#define	TE_SUPERSPIKE		1
#define	TE_GUNSHOT			2
#define	TE_EXPLOSION		3
#define	TE_TAREXPLOSION		4
#define	TE_LIGHTNING1		5
#define	TE_LIGHTNING2		6
#define	TE_WIZSPIKE			7
#define	TE_KNIGHTSPIKE		8
#define	TE_LIGHTNING3		9
#define	TE_LAVASPLASH		10
#define	TE_TELEPORT			11
#define	TE_BLOOD			12
#define	TE_LIGHTNINGBLOOD	13

#ifdef FTE_PEXT_TE_BULLET
// FTE QW effects; beam references follow the negotiated entity format.
# define TE_BULLET				14	// position
# define TEQW_SUPERBULLET		15	// position
# define TEQW_RAILTRAIL			17	// start, end
# define TEQW_BEAM				18	// entity, start, end
# define TEQW_EXPLOSION2		19	// position, palette start byte, palette length byte
# define TEQW_NQEXPLOSION		20	// position
# define TEQW_NQGUNSHOT			21	// position, without a count byte
#endif

// DarkPlaces effects, which FTE servers send without negotiation.
#define	TEDP_BLOOD				50	// position, velocity chars, count byte
#define	TEDP_SPARK				51	// position, velocity chars, count byte
#define	TEDP_BLOODSHOWER		52	// mins, maxs, speed coord, count short
#define	TEDP_EXPLOSIONRGB		53	// position, color bytes
#define	TEDP_PARTICLECUBE		54	// mins, maxs, velocity, count short, color byte, gravity byte, jitter coord
#define	TEDP_PARTICLERAIN		55	// mins, maxs, velocity, count short, color byte
#define	TEDP_PARTICLESNOW		56	// mins, maxs, velocity, count short, color byte
#define	TEDP_GUNSHOTQUAD		57	// position
#define	TEDP_SPIKEQUAD			58	// position
#define	TEDP_SUPERSPIKEQUAD		59	// position
#define	TEDP_EXPLOSIONQUAD		70	// position
#define	TEDP_SMALLFLASH			72	// position
#define	TEDP_CUSTOMFLASH		73	// position, radius byte, lifetime byte, color bytes
#define	TEDP_FLAMEJET			74	// position, velocity, count byte
#define	TEDP_PLASMABURN			75	// position
#define	TEDP_TEI_G3				76	// start, end, angles
#define	TEDP_SMOKE				77	// position, direction, count byte
#define	TEDP_TEI_BIGEXPLOSION	78	// position
#define	TEDP_TEI_PLASMAHIT		79	// position, direction, count byte

//==============================================

#define NQ_TE_EXPLOSION2	12
#define NQ_TE_BEAM			13

//==============================================

#define	DEFAULT_VIEWHEIGHT	22

//==============================================

/*
==========================================================
  ELEMENTS COMMUNICATED ACROSS THE NET
==========================================================
*/

#define	MAX_CLIENTS		32

#define	UPDATE_BACKUP	64	// copies of entity_state_t to keep buffered (must be power of two)
#define	UPDATE_MASK		(UPDATE_BACKUP - 1)

#ifdef FTE_PEXT2_REPLACEMENTDELTAS
// FTE replacement deltas.
// First byte contains the fields most likely to change constantly.
#define UF_FRAME						(1u<<0)
#define UF_ORIGINXY						(1u<<1)
#define UF_ORIGINZ						(1u<<2)
#define UF_ANGLESXZ						(1u<<3)
#define UF_ANGLESY						(1u<<4)
#define UF_EFFECTS						(1u<<5)
#define UF_PREDINFO						(1u<<6)					/*base RD player data; does not require PEXT2_PREDINFO*/
#define UF_EXTEND1						(1u<<7)

/*stuff which is common on ent spawning*/
#define UF_RESET						(1u<<8)					/*reset the entity state to its baseline*/
#define UF_16BIT_LERPTIME				(1u<<9)					/*16-bit frame/skin/model; LERPTIME redefines this bit*/
#define UF_MODEL						(1u<<10)
#define UF_SKIN							(1u<<11)
#define UF_COLORMAP						(1u<<12)
#define UF_SOLID						(1u<<13)
#define UF_FLAGS						(1u<<14)
#define UF_EXTEND2						(1u<<15)

/*Additional base RD fields; BONEDATA requires NEWSIZEENCODING.*/
#define UF_ALPHA						(1u<<16)
#define UF_SCALE						(1u<<17)
#define UF_BONEDATA						(1u<<18)
#define UF_DRAWFLAGS					(1u<<19)
#define UF_TAGINFO						(1u<<20)
#define UF_LIGHT						(1u<<21)
#define UF_TRAILEFFECT					(1u<<22)
#define UF_EXTEND3						(1u<<23)

#define UF_COLORMOD						(1u<<24)
#define UF_GLOW							(1u<<25)
#define UF_FATNESS						(1u<<26)
#define UF_MODELINDEX2					(1u<<27)
#define UF_GRAVITYDIR					(1u<<28)
#define UF_EFFECTS2_OLD					(1u<<29)				/*specified >8bit effects, replaced with variable length*/
#define UF_UNUSED1						(1u<<30)
#define UF_EXTEND4						(1u<<31)

/*these flags are generally not deltaed as they're changing constantly*/
#define UFP_FORWARD						(1u<<0)
#define UFP_SIDE						(1u<<1)
#define UFP_UP							(1u<<2)
#define UFP_MOVETYPE					(1u<<3)					/*deltaed*/
#define UFP_VELOCITYXY					(1u<<4)
#define UFP_VELOCITYZ					(1u<<5)
#define UFP_MSEC						(1u<<6)
#define UFP_WEAPONFRAME_OLD				(1u<<7)					// weaponframe without PEXT2_PREDINFO
#define UFP_VIEWANGLE					(1u<<7)

/* Entity references: 15-bit ID, or 15 high bits followed by a low byte. */
#define RD_ENTITYREF_EXTEND				0x8000
#define RD_ENTITYREF_MASK				0x7fff
#define RD_ENTITYREF_MAX				0x7fffff

/* Update/removal indices: 14 low ID bits, optional high byte, and a remove flag. */
#define RD_ENTITYINDEX_REMOVE			0x8000
#define RD_ENTITYINDEX_EXTEND			0x4000
#define RD_ENTITYINDEX_MASK				0x3fff
#define RD_ENTITYINDEX_MAX				0x3fffff

/* UF_TRAILEFFECT: 14-bit effect IDs. EMIT adds a second ID; bit 14 is unused. */
#define RD_TRAILEFFECT_EMIT				0x8000
#define RD_TRAILEFFECT_MASK				0x3fff

/* Base prediction movement type and independent status bits. */
#define RD_MOVETYPE_NONE				0
#define RD_MOVETYPE_WALK				3
#define RD_MOVETYPE_FLY					5
#define RD_MOVETYPE_TOSS				6
#define RD_MOVETYPE_NOCLIP				8
#define RD_MOVETYPE_BOUNCE				10
#define RD_MOVETYPE_LOCK				15						// MVDSV/ezQuake: server controls position and view angles.
#define RD_MOVETYPE_MASK				63
#define RD_MOVETYPE_JUMP_HELD			64
#define RD_MOVETYPE_ONGROUND			128

/* FTE render/solid values; ES_SOLID_BSP is not the engine's SOLID_BSP. */
#define RENDER_STEP						1
#define ES_SOLID_BSP					31

/* Hexen2 lighting modes carried by UF_DRAWFLAGS. */
#define MLS_MASK						7
#define MLS_ADDLIGHT					6

/* Hexen2 drawflags scaling origin, also used by the base RD null state. */
#define SCALE_ORIGIN_BOTTOM				32
#define SCALE_ORIGIN_TOP				64
#define SCALE_ORIGIN_ORIGIN				(SCALE_ORIGIN_TOP | SCALE_ORIGIN_BOTTOM)	// 96

/* Base replacement-delta state, independent of legacy snapshot arrays.
 * Solid bounds retain their 16-bit wire encoding; no NEWSIZEENCODING. */
typedef struct rd_entity_state_s {
	int				number;									// Entity slot, zero reserved for the world/reset marker.
	vec3_t			origin, angles;							// Position and model angles.
	unsigned int	effects;								// Full 32-bit effect mask.
	int				modelindex, modelindex2;				// Primary and optional secondary model IDs.
	int				frame, skinnum, colormap;				// Model animation and appearance.
	unsigned short	solidsize;								// Legacy FTE size16, 0 = non-solid, 31 = BSP.
	short			movement[3], velocity[3];				// Base predinfo movement and velocity (velocity / 8).
	unsigned short	weaponframe;							// Legacy predinfo weapon animation, up to 32767.
	byte			pmovetype, msec;						// Prediction movement/ground flags and update age.
	byte			dpflags, trans, scale;					// Render flags, opacity (255 opaque), scale (16 identity).
	byte			colourmod[3];							// RGB multiplier, 32 identity.
	byte			drawflags, abslight;					// Hexen2 appearance fields, parsed without HEXEN2 negotiation.
	unsigned int	tagentity;								// Attachment parent entity reference.
	byte			tagindex;								// Attachment tag; 255 is the special portal value.
	unsigned short	light[4];								// Dynamic-light components.
	byte			lightstyle, lightpflags;				// Dynamic-light style and flags.
	unsigned short	traileffect, emiteffect;				// Optional particle effect IDs.
	byte			glowsize, glowcolour, glowmod[3];		// Glow appearance, RGB identity 32.
	signed char		fatness;								// Signed model expansion.
	byte			gravitydir[2];							// Optional encoded gravity direction.
} rd_entity_state_t;
#endif // FTE_PEXT2_REPLACEMENTDELTAS

// entity_state_t is the information conveyed from the server
// in an update message
typedef struct entity_state_s {
	int		number;			// edict index
	int		flags;			// nolerp, etc
	vec3_t	origin;
	vec3_t	angles;
	int		modelindex;
	int		frame;
	int		colormap;
	int		skinnum;
	int		effects;
#ifdef FTE_PEXT_SCALE
	byte		scale;		// 1/16 units, 0 = unset (unscaled)
#endif
#ifdef FTE_PEXT_TRANS
	byte		trans;
#endif
#ifdef FTE_PEXT_COLOURMOD
	byte		colourmod[3];
#endif
} entity_state_t;

#ifdef MVD_PEXT1_SIMPLEPROJECTILE
#define MAX_SIMPLEPROJECTILES	64
typedef struct sprojectile_state_s {
	int		number;			// edict index
	int		flags;			// nolerp, etc
	int		sflag;
	int		owner;
	int		fproj_num;
	float	time_offset;
	float	time;
	vec3_t	origin;
	vec3_t	angles;
	int		modelindex;
	vec3_t	velocity;
} sprojectile_state_t;
#endif // MVD_PEXT1_SIMPLEPROJECTILE

#define	MAX_PACKET_ENTITIES			64	// doesn't include nails
#define MAX_PEXT256_PACKET_ENTITIES 256	// up to 256 ents, look FTE_PEXT_256PACKETENTITIES
#define	MAX_MVD_PACKET_ENTITIES		300	// !!! MUST not be less than any of above values!!!

typedef struct packet_entities_s {
	int				num_entities;
	entity_state_t	entities[MAX_MVD_PACKET_ENTITIES];
} packet_entities_t;

typedef struct usercmd_s {
	byte	msec;
	vec3_t	angles;
	short	forwardmove;
	short	sidemove;
	short	upmove;
	byte	buttons;
	byte	impulse;
#ifdef MVD_PEXT1_WEAPONPREDICTION
	byte	impulse_pred; // for antilag 1
#endif
} usercmd_t;

//==============================================

// usercmd button bits
#define BUTTON_ATTACK	(1 << 0)
#define BUTTON_JUMP		(1 << 1)
#define BUTTON_USE		(1 << 2)
#define BUTTON_ATTACK2	(1 << 3)

//==============================================

// demo recording
// TODO: Make into an enum.
#define dem_cmd			0 // A user cmd movement message.
#define dem_read		1 // A net message.
#define dem_set			2 // Appears only once at the beginning of a demo, 
						  // contains the outgoing / incoming sequence numbers at demo start.
#define dem_multiple	3 // MVD ONLY. This message is directed to several clients.
#define	dem_single		4 // MVD ONLY. This message is directed to a single client.
#define dem_stats		5 // MVD ONLY. Stats update for a player.
#define dem_all			6 // MVD ONLY. This message is directed to all clients.

//==============================================

//
// Used for saving a temporary list of temp entities.

#ifndef SERVERONLY
# define	MAX_TEMP_ENTITIES 32
typedef struct temp_entity_s {
	vec3_t	pos;	// Position of temp entity.
	float	time;	// Time of temp entity.
	int		type;	// Type of temp entity.
} temp_entity_t;

typedef struct temp_entity_list_s {
	temp_entity_t	list[MAX_TEMP_ENTITIES];
	int				count;
} temp_entity_list_t;
#endif // !SERVERONLY

//==============================================

#ifdef MVD_PEXT1_HIDDEN_MESSAGES
// hidden messages inserted into .mvd files
// embedded in dem_multiple(0) - should be safely skipped in clients
// format is <int:length> <short:type>*   where <type> is duplicated if 0xFFFF.  <length> is length of the data packet, not the header
enum {
	mvdhidden_antilag_position				= 0x0000,	// mvdhidden_antilag_position_header_t mvdhidden_antilag_position_t*
	mvdhidden_usercmd						= 0x0001,	// <byte: playernum> <byte:dropnum> <byte: msec, vec3_t: angles, short[3]: forward side up> <byte: buttons> <byte: impulse>
	mvdhidden_usercmd_weapons				= 0x0002,	// <byte: source playernum> <int: items> <byte[4]: ammo> <byte: result> <byte*: weapon priority (nul terminated)>
	mvdhidden_demoinfo						= 0x0003,	// <short: block#> <byte[] content>
	mvdhidden_commentary_track				= 0x0004,	// <byte: track#> [todo... <byte: audioformat> <string: short-name> <string: author(s)> <float: start-offset>?]
	mvdhidden_commentary_data				= 0x0005,	// <byte: track#> [todo... format-specific]
	mvdhidden_commentary_text_segment		= 0x0006,	// <byte: track#> [todo... <float: duration> <string: text (utf8)>]
	mvdhidden_dmgdone						= 0x0007,	// <byte: type-flags> <short: damaged ent#> <short: damaged ent#> <short: damage>
	mvdhidden_usercmd_weapons_ss			= 0x0008,	// (same format as mvdhidden_usercmd_weapons)
	mvdhidden_usercmd_weapon_instruction	= 0x0009,	// <byte: playernum> <byte: flags> <int: sequence#> <int: mode> <byte[10]: weaponlist>
	mvdhidden_paused_duration				= 0x000A,	// <byte: msec> ... actual time elapsed, not gametime (can be used to keep stream running) ... expected to be QTV only
	mvdhidden_demo_start_timestamp_ms		= 0x000B,	// <uint64: unix timestamp milliseconds at demo start>
	mvdhidden_extended						= 0xFFFF	// doubt we'll ever get here: read next short...
};

#define sizeof_mvdhidden_block_header_t_usercmd (1 + 1 + 1 + 3 * 4 + 3 * 2 + 1 + 1)
#define sizeof_mvdhidden_usercmd_weapon_instruction (1 + 1 + 4 + 4 + 10)

typedef struct {
	int				length;		// this is the number of bytes in the packet, not including this header
	unsigned short	type_id;	// If 0xFFFF, read again to extend range
} mvdhidden_block_header_t;

#define sizeof_mvdhidden_block_header_t_range0 (4 + 2)

typedef struct {
	byte playernum;
	byte players;
	unsigned int incoming_seq;
	float server_time;
	float target_time;
} mvdhidden_antilag_position_header_t;

#define sizeof_mvdhidden_antilag_position_header_t (1 + 1 + 4 + 4 + 4)

typedef struct {
	float clientpos[3];
	float pos[3];
	byte playernum;
	byte msec;
	byte predmodel;
} mvdhidden_antilag_position_t;

#define sizeof_mvdhidden_antilag_position_t (12 + 12 + 1 + 1 + 1)

#define MVDHIDDEN_DMGDONE_SPLASHDAMAGE    (1 << 15)

// mvdhidden_usercmd_weapon_instruction
#define MVDHIDDEN_SSWEAPON_PENDING        1
#define MVDHIDDEN_SSWEAPON_HIDE_AXE       2
#define MVDHIDDEN_SSWEAPON_HIDE_SG        4
#define MVDHIDDEN_SSWEAPON_HIDEONDEATH    8
#define MVDHIDDEN_SSWEAPON_WASFIRING     16
#define MVDHIDDEN_SSWEAPON_ENABLED       32
#define MVDHIDDEN_SSWEAPON_FORGETORDER   64

#endif // MVD_PEXT1_HIDDEN_MESSAGES

//==============================================

#define MAX_SCOREBOARDNAME	16
#define	MAX_INFO_STRING		1024

#endif // __PROTOCOL_H__
