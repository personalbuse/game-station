//! SSE2/SSSE3/SSE4.1 operations used by Gopher64 RSP, expressed in wasm SIMD128.
#![allow(non_camel_case_types)]
use std::arch::wasm32::*;
pub type __m128i = v128;
pub use std::arch::wasm32::{
    i8x16_eq as _mm_cmpeq_epi8, i8x16_narrow_i16x8 as _mm_packs_epi16,
    i8x16_splat as _mm_set1_epi8, i16x8_add as _mm_add_epi16, i16x8_add_sat as _mm_adds_epi16,
    i16x8_eq as _mm_cmpeq_epi16, i16x8_gt as _mm_cmpgt_epi16, i16x8_lt as _mm_cmplt_epi16,
    i16x8_max as _mm_max_epi16, i16x8_min as _mm_min_epi16, i16x8_mul as _mm_mullo_epi16,
    i16x8_narrow_i32x4 as _mm_packs_epi32, i16x8_shl as _mm_slli_epi16,
    i16x8_shr as _mm_srai_epi16, i16x8_splat as _mm_set1_epi16, i16x8_sub as _mm_sub_epi16,
    i16x8_sub_sat as _mm_subs_epi16, i32x4_splat as _mm_set1_epi32,
    u16x8_add_sat as _mm_adds_epu16, u16x8_shr as _mm_srli_epi16, u16x8_sub_sat as _mm_subs_epu16,
    v128_and as _mm_and_si128, v128_or as _mm_or_si128, v128_xor as _mm_xor_si128,
};
pub fn _mm_setzero_si128() -> v128 {
    i32x4_splat(0)
}
pub fn _mm_set_epi8(
    p: i8,
    o: i8,
    n: i8,
    m: i8,
    l: i8,
    k: i8,
    j: i8,
    i: i8,
    h: i8,
    g: i8,
    f: i8,
    e: i8,
    d: i8,
    c: i8,
    b: i8,
    a: i8,
) -> v128 {
    i8x16(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p)
}
pub fn _mm_set_epi16(h: i16, g: i16, f: i16, e: i16, d: i16, c: i16, b: i16, a: i16) -> v128 {
    i16x8(a, b, c, d, e, f, g, h)
}
pub fn _mm_movemask_epi8(a: v128) -> i32 {
    i8x16_bitmask(a) as i32
}
pub fn _mm_andnot_si128(a: v128, b: v128) -> v128 {
    v128_andnot(b, a)
}
pub fn _mm_blendv_epi8(a: v128, b: v128, mask: v128) -> v128 {
    v128_bitselect(b, a, i8x16_shr(mask, 7))
}
pub fn _mm_shuffle_epi8(a: v128, mask: v128) -> v128 {
    i8x16_swizzle(a, v128_and(mask, u8x16_splat(0x8f)))
}
pub fn _mm_unpacklo_epi16(a: v128, b: v128) -> v128 {
    i16x8_shuffle::<0, 8, 1, 9, 2, 10, 3, 11>(a, b)
}
pub fn _mm_unpackhi_epi16(a: v128, b: v128) -> v128 {
    i16x8_shuffle::<4, 12, 5, 13, 6, 14, 7, 15>(a, b)
}
pub fn _mm_mulhi_epi16(a: v128, b: v128) -> v128 {
    i16x8_shuffle::<1, 3, 5, 7, 9, 11, 13, 15>(
        i32x4_extmul_low_i16x8(a, b),
        i32x4_extmul_high_i16x8(a, b),
    )
}
pub fn _mm_mulhi_epu16(a: v128, b: v128) -> v128 {
    i16x8_shuffle::<1, 3, 5, 7, 9, 11, 13, 15>(
        u32x4_extmul_low_u16x8(a, b),
        u32x4_extmul_high_u16x8(a, b),
    )
}
// The upstream switches pass constant indices to these functions.
macro_rules! lane {
    ($get:ident,$set:ident,$ty:ty,$n:literal,$val:ty) => {
        #[inline(always)]
        pub fn $get(v: v128, i: usize) -> $val {
            let lanes = unsafe { std::mem::transmute::<v128, [$ty; $n]>(v) };
            lanes[i] as $val
        }
        #[inline(always)]
        pub fn $set(v: v128, x: $val, i: usize) -> v128 {
            let mut lanes = unsafe { std::mem::transmute::<v128, [$ty; $n]>(v) };
            lanes[i] = x as $ty;
            unsafe { std::mem::transmute::<[$ty; $n], v128>(lanes) }
        }
    };
}
lane!(_mm_extract_epi16, _mm_insert_epi16, u16, 8, i32);
lane!(_mm_extract_epi32, _mm_insert_epi32, i32, 4, i32);
lane!(_mm_extract_epi64, _mm_insert_epi64, i64, 2, i64);
