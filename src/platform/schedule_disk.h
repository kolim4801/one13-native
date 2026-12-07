// JA2 Native Port: Windows i686 disk layout for SCHEDULENODE / _OLD_SCHEDULENODE (E-5).
// Both structs start with a `next` pointer that upstream writes raw (4 bytes on
// i686, 8 on LP64). The remaining fields are naturally aligned on both ABIs and
// contiguous on disk, so the disk record is a 4-byte zeroed pointer slot followed
// by the fields in declaration order. Little-endian hosts only (arm64, x86_64).
#pragma once
#include <string.h>

#define JA2N_DISK_SIZE_SCHEDULENODE 52
#define JA2N_DISK_SIZE_OLD_SCHEDULENODE 36

template<class T> constexpr size_t ja2n_schedule_disk_size()
{
	return 4 + sizeof( T::usTime ) + sizeof( T::usData1 ) + sizeof( T::usData2 ) + sizeof( T::ubAction )
		+ sizeof( T::ubScheduleID ) + sizeof( T::ubSoldierID ) + sizeof( T::usFlags );
}

#define JA2N_SCHED_FIELDS( X ) X( usTime ) X( usData1 ) X( usData2 ) X( ubAction ) X( ubScheduleID ) X( ubSoldierID ) X( usFlags )

template<class T> static inline void ja2n_unpack_schedule( T *s, const unsigned char *w )
{
	size_t o = 4;
#define JA2N_SCHED_UNPACK( f ) memcpy( &s->f, w + o, sizeof( s->f ) ); o += sizeof( s->f );
	JA2N_SCHED_FIELDS( JA2N_SCHED_UNPACK )
#undef JA2N_SCHED_UNPACK
	s->next = NULL;
}

template<class T> static inline void ja2n_pack_schedule( const T *s, unsigned char *w )
{
	size_t o = 4;
	memset( w, 0, 4 );
#define JA2N_SCHED_PACK( f ) memcpy( w + o, &s->f, sizeof( s->f ) ); o += sizeof( s->f );
	JA2N_SCHED_FIELDS( JA2N_SCHED_PACK )
#undef JA2N_SCHED_PACK
}
