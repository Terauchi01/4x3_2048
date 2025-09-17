#pragma once
#include <assert.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>

#include "play_table_h.h"
#include "play_table_v.h"
using namespace std;

int rotate[4][12] = {
    {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11},
    {8, 9, 10, 11, 4, 5, 6, 7, 0, 1, 2, 3},
    {3, 2, 1, 0, 7, 6, 5, 4, 11, 10, 9, 8},
    {11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0}};

struct state_t {
  int board[12];
  int score;

  void print() const {
    for (int j = 0; j < 3; j++) {
      for (int i = 0; i < 4; i++) {
        printf("%3d", board[j * 4 + i]);
      }
      printf("\n");
    }
    printf("score = %d\n", score);
  }
  state_t clone() const {
    state_t ret;
    for (int i = 0; i < 12; i++) ret.board[i] = board[i];
    ret.score = score;
    return ret;
  }
};

inline void putNewTile(state_t *state) {
  int empty[12];
  int count = 0;
  for (int i = 0; i < 12; i++) {
    if (state->board[i] == 0) {
      empty[count++] = i;
    }
  }
  if (count != 0) {
    int pos = empty[rand() % count];
    state->board[pos] = ((double)rand() / RAND_MAX) < 0.9 ? 1 : 2;
  }
}

inline void putNewTile(state_t *state, mt19937 &mt) {
  int empty[12];
  int count = 0;
  for (int i = 0; i < 12; i++) {
    if (state->board[i] == 0) {
      empty[count++] = i;
    }
  }
  if (count != 0) {
    int pos = empty[uniform_int_distribution<>(0, count - 1)(mt)];
    state->board[pos] =
        (uniform_real_distribution<>(0.0, 1.0)(mt) < 0.9) ? 1 : 2;
  }
}

inline state_t initGame() {
  state_t state;
  memset(&state.board, 0, sizeof(int) * 12);
  state.score = 0;
  putNewTile(&state);
  putNewTile(&state);
  return state;
}

inline bool play_up(const state_t &org, state_t *dest) {
  bool moved = false;
  int score = org.score;
  const play_table_v &ta048 = pde_v[org.board[8]][org.board[4]][org.board[0]];
  dest->board[0] = ta048.p0;
  dest->board[4] = ta048.p1;
  dest->board[8] = ta048.p2;
  score += ta048.sc;
  moved = moved || ta048.flg;

  const play_table_v &ta159 = pde_v[org.board[9]][org.board[5]][org.board[1]];
  dest->board[1] = ta159.p0;
  dest->board[5] = ta159.p1;
  dest->board[9] = ta159.p2;
  score += ta159.sc;
  moved = moved || ta159.flg;

  const play_table_v &ta2610 = pde_v[org.board[10]][org.board[6]][org.board[2]];
  dest->board[2] = ta2610.p0;
  dest->board[6] = ta2610.p1;
  dest->board[10] = ta2610.p2;
  score += ta2610.sc;
  moved = moved || ta2610.flg;

  const play_table_v &ta3711 = pde_v[org.board[11]][org.board[7]][org.board[3]];
  dest->board[3] = ta3711.p0;
  dest->board[7] = ta3711.p1;
  dest->board[11] = ta3711.p2;
  score += ta2610.sc;
  moved = moved || ta2610.flg;
  dest->score = score;
  return moved;
}

inline bool play_rt(const state_t &org, state_t *dest) {
  bool moved = false;
  int score = org.score;
  const play_table_h &ta3210 = pde_h[org.board[0]][org.board[1]][org.board[2]][org.board[3]];
  dest->board[3] = ta3210.p0;
  dest->board[2] = ta3210.p1;
  dest->board[1] = ta3210.p2;
  dest->board[0] = ta3210.p3;
  score += ta3210.sc;
  moved = moved || ta3210.flg;

  const play_table_h &ta7654 = pde_h[org.board[4]][org.board[5]][org.board[6]][org.board[7]];
  dest->board[7] = ta7654.p0;
  dest->board[6] = ta7654.p1;
  dest->board[5] = ta7654.p2;
  dest->board[4] = ta7654.p3;
  score += ta7654.sc;
  moved = moved || ta7654.flg;

  const play_table_h &ta111098 = pde_h[org.board[11]][org.board[10]][org.board[9]][org.board[8]];
  dest->board[11] = ta111098.p0;
  dest->board[10] = ta111098.p1;
  dest->board[9] = ta111098.p2;
  dest->board[8] = ta111098.p3;
  score += ta111098.sc;
  moved = moved || ta111098.flg;
  dest->score = score;
  return moved;
}

inline bool play_dw(const state_t &org, state_t *dest) {
  bool moved = false;
  int score = org.score;
  const play_table_v &ta840 = pde_v[org.board[0]][org.board[4]][org.board[8]];
  dest->board[8] = ta840.p0;
  dest->board[4] = ta840.p1;
  dest->board[0] = ta840.p2;
  score += ta840.sc;
  moved = moved || ta840.flg;

  const play_table_v &ta951 = pde_v[org.board[1]][org.board[5]][org.board[9]];
  dest->board[9] = ta951.p0;
  dest->board[5] = ta951.p1;
  dest->board[1] = ta951.p2;
  score += ta951.sc;
  moved = moved || ta951.flg;

  const play_table_v &ta1062 = pde_v[org.board[2]][org.board[6]][org.board[10]];
  dest->board[10] = ta1062.p0;
  dest->board[6] = ta1062.p1;
  dest->board[2] = ta1062.p2;
  score += ta1062.sc;
  moved = moved || ta1062.flg;

  const play_table_v &ta1173 = pde_v[org.board[3]][org.board[7]][org.board[11]];
  dest->board[11] = ta1173.p0;
  dest->board[7] = ta1173.p1;
  dest->board[3] = ta1173.p2;
  score += ta1173.sc;
  moved = moved || ta1173.flg;
  dest->score = score;
  return moved;
}

inline bool play_lf(const state_t &org, state_t *dest) {
  bool moved = false;
  int score = org.score;
  const play_table_h &ta0123 = pde_h[org.board[3]][org.board[2]][org.board[1]][org.board[0]];
  dest->board[0] = ta0123.p0;
  dest->board[1] = ta0123.p1;
  dest->board[2] = ta0123.p2;
  dest->board[3] = ta0123.p3;
  score += ta0123.sc;
  moved = moved || ta0123.flg;

  const play_table_h &ta4567 = pde_h[org.board[7]][org.board[6]][org.board[5]][org.board[4]];
  dest->board[4] = ta4567.p0;
  dest->board[5] = ta4567.p1;
  dest->board[6] = ta4567.p2;
  dest->board[7] = ta4567.p3;
  score += ta4567.sc;
  moved = moved || ta4567.flg;

  const play_table_h &ta891011 = pde_h[org.board[11]][org.board[10]][org.board[9]][org.board[8]];
  dest->board[8] = ta891011.p0;
  dest->board[9] = ta891011.p1;
  dest->board[10] = ta891011.p2;
  dest->board[11] = ta891011.p3;
  score += ta891011.sc;
  moved = moved || ta891011.flg;
  dest->score = score;
  return moved;
}

inline bool play_core_v(const state_t &org, state_t *dest, int i0, int i1, int i2,
                      int i3, int i4, int i5, int i6, int i7, int i8, int i9, int i10, int i11) {
  const play_table_v &ta048 = pde_v[org.board[8]][org.board[4]][org.board[0]];
  const play_table_v &ta159 = pde_v[org.board[9]][org.board[5]][org.board[1]];
  const play_table_v &ta2610 = pde_v[org.board[10]][org.board[6]][org.board[2]];
  const play_table_v &ta3711 = pde_v[org.board[11]][org.board[7]][org.board[3]];
  if ((ta048.flg + ta159.flg + ta2610.flg + ta3711.flg) == 0) return false;
  dest->board[i0] = ta048.p0;
  dest->board[i1] = ta048.p1;
  dest->board[i2] = ta048.p2;
  dest->board[i3] = ta159.p0;
  dest->board[i4] = ta159.p1;
  dest->board[i5] = ta159.p2;
  dest->board[i6] = ta2610.p0;
  dest->board[i7] = ta2610.p1;
  dest->board[i8] = ta2610.p2;
  dest->board[i9] = ta3711.p0;
  dest->board[i10] = ta3711.p1;
  dest->board[i11] = ta3711.p2;
  dest->score = org.score + ta048.sc + ta159.sc + ta2610.sc + ta3711.sc;

  return true;
}

inline bool play_core_h(const state_t &org, state_t *dest, int i0, int i1, int i2,
                      int i3, int i4, int i5, int i6, int i7, int i8, int i9, int i10, int i11) {
const play_table_h &ta0123 = pde_h[org.board[3]][org.board[2]][org.board[1]][org.board[0]];
const play_table_h &ta4567 = pde_h[org.board[7]][org.board[6]][org.board[5]][org.board[4]];
const play_table_h &ta891011 = pde_h[org.board[11]][org.board[10]][org.board[9]][org.board[8]];
  if ((ta0123.flg + ta4567.flg + ta891011.flg) == 0) return false;
  dest->board[i0] = ta0123.p0;
  dest->board[i1] = ta0123.p1;
  dest->board[i2] = ta0123.p2;
  dest->board[i3] = ta0123.p3;
  dest->board[i4] = ta4567.p0;
  dest->board[i5] = ta4567.p1;
  dest->board[i6] = ta4567.p2;
  dest->board[i7] = ta4567.p3;
  dest->board[i8] = ta891011.p0;
  dest->board[i9] = ta891011.p1;
  dest->board[i10] = ta891011.p2;
  dest->board[i11] = ta891011.p3;
  dest->score = org.score + ta0123.sc + ta4567.sc + ta891011.sc;

  return true;
}

// 0  1  2  3
// 4  5  6  7
// 8  9 10 11
// 動く方向と現在の盤面と動いた後を格納するためのポインタ
inline bool play(int d, const state_t &org, state_t *dest) {
  switch (d) {
    case 0: /* UP */
      return play_core_v(org, dest, 0, 4, 8, 1, 5, 9, 2, 6, 10, 3, 7, 11);
      break;
    case 1: /* RT */
      return play_core_h(org, dest, 3, 2, 1, 0, 7, 6, 5, 4, 11, 10, 9, 8);
      break;
    case 2: /* DW */
      return play_core_v(org, dest, 8, 4, 0, 9, 5, 1, 10, 6, 2, 11, 7, 3);
      break;
    case 3: /* LF */
      return play_core_h(org, dest, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11);
      break;
  }
  assert(false);
  return false;
}

inline bool gameOver(const state_t &org) {
  state_t ns;
  if (play(0, org, &ns)) return false;
  if (play(1, org, &ns)) return false;
  if (play(2, org, &ns)) return false;
  if (play(3, org, &ns)) return false;
  return true;
}

inline void print_state_and_ev(FILE *fp, int turn, const state_t &state,
                               const double ev[], int selected) {
  fprintf(fp, "state-ev {");
  fprintf(fp, "'turn':%d,'board':[%d", turn, state.board[0]);
  for (int i = 1; i < 9; i++) fprintf(fp, ",%d", state.board[i]);
  fprintf(fp, "],'score':%d,'evs':[%lf", state.score, ev[0]);
  for (int d = 1; d < 4; d++) fprintf(fp, ",%lf", ev[d]);
  fprintf(fp, "],'selected':%d}\n", selected);
}
