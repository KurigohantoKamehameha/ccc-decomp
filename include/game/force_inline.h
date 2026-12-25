#ifndef GAME_FORCE_INLINE_H
#define GAME_FORCE_INLINE_H

// SNC stops inlining in very large functions; their helpers have to insist.
#define FORCE_INLINE static inline __attribute__((always_inline))

#endif
