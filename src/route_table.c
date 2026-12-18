#include "route.h"

/* 2026 校赛决赛赛道（840 x 280 cm）的 zby_stm32car 路径表。
 * 由 track-console 从 plugin/data/track.json 生成；请勿手工改行后再次生成。
 *
 * 字段：{ distance_cm, tolerance_cm, action, speed_cm_s, angle_deg,
 *         corner_arc_enabled, arc_radius_cm }，与 include/route.h 的 RouteStep 一致。
 * distance 是距上一起点/路口参考点的相对里程；tolerance 为确认窗口。
 * arc_radius_cm 对圆弧行显式给出（来源 0 时取 carsimu 默认 11.5 cm）；非圆弧行为 0。
 * 非 90° 圆弧仅在显式半径 >0 时启用，旧 6 字段表的非 90° 自定义转角保持原枢轴控制。
 *
 * 与 carsimu / 竞赛 10 列表的换算：
 *  - HEXAGON 行映射为 CUSTOM_TURN + 圆弧，保留角和半径（zby 无六边形状态机）；
 *  - 非圆弧行的 turn_approach_cm 已折入 distance（含 STRAIGHT 缺口行）；
 *  - 速度截断到 160 cm/s；容差为 min(5 cm, 20% 段长)；
 *  - 未写入每行 turn_speed / short_link_cm，转弯速度沿用固件标定。
 */
#ifndef ROUTE_SCHEME_SELECT
#define ROUTE_SCHEME_SELECT 1
#endif

const RouteStep route[] = {
#if (ROUTE_SCHEME_SELECT == 1)
    /* SCHEME_NAME: 赛道A · 九宫格138 */
    { 49.00f, 5.00f, CUSTOM_TURN, 160, 45.0f, false, 0.00f }, /* start_mid -> chamf_bot (+45°枢轴) */
    { 23.00f, 4.60f, CUSTOM_TURN, 100, 45.0f, false, 0.00f }, /* chamf_bot -> chamf_top (+45°枢轴) */
    { 72.00f, 5.00f, STRAIGHT, 160, 0.0f, false, 0.00f }, /* chamf_top -> step_L_top -> step_R_top (直冲跨过60cm U型缺口, 保持位姿丢线不减速) */
    { 136.00f, 5.00f, CUSTOM_TURN, 160, -120.0f, false, 0.00f }, /* step_R_top -> R (过60°交叉X, L120枢轴) */
    { 40.00f, 5.00f, CUSTOM_TURN, 130, -120.0f, false, 0.00f }, /* R -> Apex (L120枢轴) */
    { 68.00f, 5.00f, CUSTOM_TURN, 160, -120.0f, false, 0.00f }, /* Apex -> B (过60°交叉X, L120枢轴) */
    { 130.00f, 5.00f, CUSTOM_TURN, 160, -45.0f, true, 11.50f }, /* B -> D_L 入九宫格138 (L45圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(0,0) -> G(0,1) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(0,1) -> G(1,1) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(1,1) -> G(1,0) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(1,0) -> G(0,0) 重访D_L (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(0,0) -> G(0,1) (R90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(0,1) -> G(1,1) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(1,1) -> G(1,2) (L90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(1,2) -> G(0,2) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(0,2) -> G(0,3) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(0,3) -> G(1,3) (R90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(1,3) -> G(1,2) (L90圆弧) */
    { 58.00f, 5.00f, RIGHT, 160, 0.0f, true, 9.50f }, /* G(1,2) -> G(2,2)直穿 -> G(3,2) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(3,2) -> G(3,1) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(3,1) -> G(2,1) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(2,1) -> G(2,2) (R90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(2,2) -> G(3,2) (L90圆弧) */
    { 26.00f, 5.00f, CUSTOM_TURN, 90, 45.0f, true, 11.50f }, /* G(3,2) -> D_R 出九宫格 (R45圆弧) */
    { 24.00f, 4.80f, RIGHT, 70, 0.0f, true, 11.50f }, /* D_R -> jog_L_top (R90) */
    { 48.00f, 5.00f, LEFT, 160, 0.0f, true, 11.50f }, /* jog_L_top -> jog_L_bot (L90, 右侧虚线靠左守实线) */
    { 82.00f, 5.00f, LEFT, 160, 0.0f, true, 11.50f }, /* jog_L_bot -> v140_bot (L90, 右侧虚线靠左守实线) */
    { 145.00f, 5.00f, RIGHT, 160, 0.0f, true, 11.50f }, /* v140_bot -> v140_top (R90, 右侧虚线靠左守实线) */
    { 91.00f, 5.00f, CUSTOM_TURN, 160, 150.0f, false, 0.00f }, /* v140_top -> U0 (R150紧凑枢轴入上环左侧U0->U1) */
    { 1.00f, 0.25f, CUSTOM_TURN, 115, -120.0f, true, 28.50f }, /* U0->U1->U2->U3 局部INS圆弧高速绕上环 (R=28.5, L120直达U2->U3) */
    { 29.00f, 5.00f, CUSTOM_TURN, 120, 6.0f, false, 0.00f }, /* U2->U3 八字中心 (门禁1cm防漏U3, 见斜交叉锁航向ap=5微调+6°对齐U3->L5) */
    { 55.00f, 5.00f, CUSTOM_TURN, 115, 72.0f, false, 0.00f }, /* U3->L5 环岛右下折角 (门禁27cm/脱线33cm, 紧凑枢轴ap=5过72°尖角防无负压外抛) */
    { 72.00f, 5.00f, CUSTOM_TURN, 110, 72.0f, false, 0.00f }, /* L5->L4->ret_R (纯惯导直冲25cm跨过八字底边横线, 见底边长直道即R72上240巡线) */
    { 700.00f, 5.00f, STOP, 160, 0.0f, false, 0.00f }, /* ret_R -> ret_L (720.29cm直道终点T杠停车) */
#elif (ROUTE_SCHEME_SELECT == 2)
    /* SCHEME_NAME: 赛道A · 九宫格349 */
    { 49.00f, 5.00f, CUSTOM_TURN, 160, 45.0f, false, 0.00f }, /* start_mid -> chamf_bot (+45°枢轴) */
    { 23.00f, 4.60f, CUSTOM_TURN, 100, 45.0f, false, 0.00f }, /* chamf_bot -> chamf_top (+45°枢轴) */
    { 72.00f, 5.00f, STRAIGHT, 160, 0.0f, false, 0.00f }, /* chamf_top -> step_L_top -> step_R_top (直冲跨过60cm U型缺口, 保持位姿丢线不减速) */
    { 136.00f, 5.00f, CUSTOM_TURN, 160, -120.0f, false, 0.00f }, /* step_R_top -> R (过60°交叉X, L120枢轴) */
    { 40.00f, 5.00f, CUSTOM_TURN, 130, -120.0f, false, 0.00f }, /* R -> Apex (L120枢轴) */
    { 68.00f, 5.00f, CUSTOM_TURN, 160, -120.0f, false, 0.00f }, /* Apex -> B (过60°交叉X, L120枢轴) */
    { 130.00f, 5.00f, CUSTOM_TURN, 160, 45.0f, true, 11.50f }, /* B -> D_L 入九宫格349 (R45圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(0,0) -> G(1,0) (L90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(1,0) -> G(1,1) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(1,1) -> G(2,1) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(2,1) -> G(2,0) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(2,0) -> G(1,0) (R90圆弧) */
    { 58.00f, 5.00f, LEFT, 160, 0.0f, true, 9.50f }, /* G(1,0) -> G(1,1)直穿 -> G(1,2) (L90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(1,2) -> G(0,2) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(0,2) -> G(0,3) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(0,3) -> G(1,3) (R90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(1,3) -> G(1,2) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(1,2) -> G(2,2) (L90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(2,2) -> G(2,3) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(2,3) -> G(3,3) 首访D_R (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(3,3) -> G(3,2) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(3,2) -> G(2,2) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(2,2) -> G(2,3) (R90圆弧) */
    { 26.00f, 5.00f, CUSTOM_TURN, 90, -45.0f, true, 11.50f }, /* G(2,3) -> D_R 出九宫格 (L45圆弧) */
    { 24.00f, 4.80f, RIGHT, 70, 0.0f, true, 11.50f }, /* D_R -> jog_L_top (R90) */
    { 48.00f, 5.00f, LEFT, 160, 0.0f, true, 11.50f }, /* jog_L_top -> jog_L_bot (L90, 右侧虚线靠左守实线) */
    { 82.00f, 5.00f, LEFT, 160, 0.0f, true, 11.50f }, /* jog_L_bot -> v140_bot (L90, 右侧虚线靠左守实线) */
    { 145.00f, 5.00f, RIGHT, 160, 0.0f, true, 11.50f }, /* v140_bot -> v140_top (R90, 右侧虚线靠左守实线) */
    { 91.00f, 5.00f, CUSTOM_TURN, 160, 150.0f, false, 0.00f }, /* v140_top -> U0 (R150紧凑枢轴入上环左侧U0->U1) */
    { 1.00f, 0.25f, CUSTOM_TURN, 115, -120.0f, true, 28.50f }, /* U0->U1->U2->U3 局部INS圆弧高速绕上环 (R=28.5, L120直达U2->U3) */
    { 29.00f, 5.00f, CUSTOM_TURN, 120, 6.0f, false, 0.00f }, /* U2->U3 八字中心 (门禁1cm防漏U3, 见斜交叉锁航向ap=5微调+6°对齐U3->L5) */
    { 55.00f, 5.00f, CUSTOM_TURN, 115, 72.0f, false, 0.00f }, /* U3->L5 环岛右下折角 (门禁27cm/脱线33cm, 紧凑枢轴ap=5过72°尖角防无负压外抛) */
    { 72.00f, 5.00f, CUSTOM_TURN, 110, 72.0f, false, 0.00f }, /* L5->L4->ret_R (纯惯导直冲25cm跨过八字底边横线, 见底边长直道即R72上240巡线) */
    { 700.00f, 5.00f, STOP, 160, 0.0f, false, 0.00f }, /* ret_R -> ret_L (720.29cm直道终点T杠停车) */
#elif (ROUTE_SCHEME_SELECT == 3)
    /* SCHEME_NAME: 赛道A · 九宫格248 */
    { 49.00f, 5.00f, CUSTOM_TURN, 160, 45.0f, false, 0.00f }, /* start_mid -> chamf_bot (+45°枢轴) */
    { 23.00f, 4.60f, CUSTOM_TURN, 100, 45.0f, false, 0.00f }, /* chamf_bot -> chamf_top (+45°枢轴) */
    { 72.00f, 5.00f, STRAIGHT, 160, 0.0f, false, 0.00f }, /* chamf_top -> step_L_top -> step_R_top (直冲跨过60cm U型缺口, 保持位姿丢线不减速) */
    { 136.00f, 5.00f, CUSTOM_TURN, 160, -120.0f, false, 0.00f }, /* step_R_top -> R (过60°交叉X, L120枢轴) */
    { 40.00f, 5.00f, CUSTOM_TURN, 130, -120.0f, false, 0.00f }, /* R -> Apex (L120枢轴) */
    { 68.00f, 5.00f, CUSTOM_TURN, 160, -120.0f, false, 0.00f }, /* Apex -> B (过60°交叉X, L120枢轴) */
    { 130.00f, 5.00f, CUSTOM_TURN, 160, 45.0f, true, 11.50f }, /* B -> D_L 入九宫格248 (R45圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(0,0) -> G(1,0) (L90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(1,0) -> G(1,1) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(1,1) -> G(2,1) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(2,1) -> G(2,0) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(2,0) -> G(1,0) (R90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(1,0) -> G(1,1) (L90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(1,1) -> G(0,1) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(0,1) -> G(0,2) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(0,2) -> G(1,2) (R90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(1,2) -> G(1,1) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(1,1) -> G(2,1) (L90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(2,1) -> G(2,2) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(2,2) -> G(3,2) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(3,2) -> G(3,1) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(3,1) -> G(2,1) (R90圆弧) */
    { 58.00f, 5.00f, RIGHT, 160, 0.0f, true, 9.50f }, /* G(2,1) -> G(2,2)直穿 -> G(2,3) (R90圆弧) */
    { 26.00f, 5.00f, CUSTOM_TURN, 90, -45.0f, true, 11.50f }, /* G(2,3) -> D_R 出九宫格 (L45圆弧) */
    { 24.00f, 4.80f, RIGHT, 70, 0.0f, true, 11.50f }, /* D_R -> jog_L_top (R90) */
    { 48.00f, 5.00f, LEFT, 160, 0.0f, true, 11.50f }, /* jog_L_top -> jog_L_bot (L90, 右侧虚线靠左守实线) */
    { 82.00f, 5.00f, LEFT, 160, 0.0f, true, 11.50f }, /* jog_L_bot -> v140_bot (L90, 右侧虚线靠左守实线) */
    { 145.00f, 5.00f, RIGHT, 160, 0.0f, true, 11.50f }, /* v140_bot -> v140_top (R90, 右侧虚线靠左守实线) */
    { 91.00f, 5.00f, CUSTOM_TURN, 160, 150.0f, false, 0.00f }, /* v140_top -> U0 (R150紧凑枢轴入上环左侧U0->U1) */
    { 1.00f, 0.25f, CUSTOM_TURN, 115, -120.0f, true, 28.50f }, /* U0->U1->U2->U3 局部INS圆弧高速绕上环 (R=28.5, L120直达U2->U3) */
    { 29.00f, 5.00f, CUSTOM_TURN, 120, 6.0f, false, 0.00f }, /* U2->U3 八字中心 (门禁1cm防漏U3, 见斜交叉锁航向ap=5微调+6°对齐U3->L5) */
    { 55.00f, 5.00f, CUSTOM_TURN, 115, 72.0f, false, 0.00f }, /* U3->L5 环岛右下折角 (门禁27cm/脱线33cm, 紧凑枢轴ap=5过72°尖角防无负压外抛) */
    { 72.00f, 5.00f, CUSTOM_TURN, 110, 72.0f, false, 0.00f }, /* L5->L4->ret_R (纯惯导直冲25cm跨过八字底边横线, 见底边长直道即R72上240巡线) */
    { 700.00f, 5.00f, STOP, 160, 0.0f, false, 0.00f }, /* ret_R -> ret_L (720.29cm直道终点T杠停车) */
#elif (ROUTE_SCHEME_SELECT == 4)
    /* SCHEME_NAME: 赛道B · 九宫格138 */
    { 49.00f, 5.00f, CUSTOM_TURN, 160, -45.0f, false, 0.00f }, /* start_mid -> chamf_bot (-45°枢轴) */
    { 23.00f, 4.60f, CUSTOM_TURN, 100, -45.0f, false, 0.00f }, /* chamf_bot -> chamf_top (-45°枢轴) */
    { 72.00f, 5.00f, STRAIGHT, 160, 0.0f, false, 0.00f }, /* chamf_top -> step_L_top -> step_R_top (直冲跨过60cm U型缺口, 保持位姿丢线不减速) */
    { 136.00f, 5.00f, CUSTOM_TURN, 160, 120.0f, false, 0.00f }, /* step_R_top -> R (过60°交叉X, R120枢轴) */
    { 40.00f, 5.00f, CUSTOM_TURN, 130, 120.0f, false, 0.00f }, /* R -> Apex (R120枢轴) */
    { 68.00f, 5.00f, CUSTOM_TURN, 160, 120.0f, false, 0.00f }, /* Apex -> B (过60°交叉X, R120枢轴) */
    { 130.00f, 5.00f, CUSTOM_TURN, 160, 45.0f, true, 11.50f }, /* B -> D_L 入九宫格138 (R45圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(0,0) -> G(0,1) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(0,1) -> G(1,1) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(1,1) -> G(1,0) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(1,0) -> G(0,0) 重访D_L (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(0,0) -> G(0,1) (L90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(0,1) -> G(1,1) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(1,1) -> G(1,2) (R90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(1,2) -> G(0,2) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(0,2) -> G(0,3) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(0,3) -> G(1,3) (L90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(1,3) -> G(1,2) (R90圆弧) */
    { 58.00f, 5.00f, LEFT, 160, 0.0f, true, 9.50f }, /* G(1,2) -> G(2,2)直穿 -> G(3,2) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(3,2) -> G(3,1) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(3,1) -> G(2,1) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(2,1) -> G(2,2) (L90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(2,2) -> G(3,2) (R90圆弧) */
    { 26.00f, 5.00f, CUSTOM_TURN, 90, -45.0f, true, 11.50f }, /* G(3,2) -> D_R 出九宫格 (L45圆弧) */
    { 24.00f, 4.80f, LEFT, 70, 0.0f, true, 11.50f }, /* D_R -> jog_L_top (L90) */
    { 48.00f, 5.00f, RIGHT, 160, 0.0f, true, 11.50f }, /* jog_L_top -> jog_L_bot (R90, 左侧虚线靠右守实线) */
    { 82.00f, 5.00f, RIGHT, 160, 0.0f, true, 11.50f }, /* jog_L_bot -> v140_bot (R90, 左侧虚线靠右守实线) */
    { 145.00f, 5.00f, LEFT, 160, 0.0f, true, 11.50f }, /* v140_bot -> v140_top (L90, 左侧虚线靠右守实线) */
    { 91.00f, 5.00f, CUSTOM_TURN, 160, -150.0f, false, 0.00f }, /* v140_top -> U0 (L150紧凑枢轴入下环左侧U0->U1) */
    { 1.00f, 0.25f, CUSTOM_TURN, 115, 120.0f, true, 28.50f }, /* U0->U1->U2->U3 局部INS圆弧高速绕下环 (R=28.5, R120直达U2->U3) */
    { 29.00f, 5.00f, CUSTOM_TURN, 120, -6.0f, false, 0.00f }, /* U2->U3 八字中心 (门禁1cm防漏U3, 见斜交叉锁航向ap=5微调-6°对齐U3->L5) */
    { 55.00f, 5.00f, CUSTOM_TURN, 115, -72.0f, false, 0.00f }, /* U3->L5 环岛右上折角 (门禁27cm/脱线33cm, 紧凑枢轴ap=5过-72°尖角防无负压外抛) */
    { 72.00f, 5.00f, CUSTOM_TURN, 110, -72.0f, false, 0.00f }, /* L5->L4->ret_R (纯惯导直冲25cm跨过八字顶边横线, 见顶边长直道即L72上240巡线) */
    { 700.00f, 5.00f, STOP, 160, 0.0f, false, 0.00f }, /* ret_R -> ret_L (720.29cm直道终点T杠停车) */
#elif (ROUTE_SCHEME_SELECT == 5)
    /* SCHEME_NAME: 赛道B · 九宫格349 */
    { 49.00f, 5.00f, CUSTOM_TURN, 160, -45.0f, false, 0.00f }, /* start_mid -> chamf_bot (-45°枢轴) */
    { 23.00f, 4.60f, CUSTOM_TURN, 100, -45.0f, false, 0.00f }, /* chamf_bot -> chamf_top (-45°枢轴) */
    { 72.00f, 5.00f, STRAIGHT, 160, 0.0f, false, 0.00f }, /* chamf_top -> step_L_top -> step_R_top (直冲跨过60cm U型缺口, 保持位姿丢线不减速) */
    { 136.00f, 5.00f, CUSTOM_TURN, 160, 120.0f, false, 0.00f }, /* step_R_top -> R (过60°交叉X, R120枢轴) */
    { 40.00f, 5.00f, CUSTOM_TURN, 130, 120.0f, false, 0.00f }, /* R -> Apex (R120枢轴) */
    { 68.00f, 5.00f, CUSTOM_TURN, 160, 120.0f, false, 0.00f }, /* Apex -> B (过60°交叉X, R120枢轴) */
    { 130.00f, 5.00f, CUSTOM_TURN, 160, -45.0f, true, 11.50f }, /* B -> D_L 入九宫格349 (L45圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(0,0) -> G(1,0) (R90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(1,0) -> G(1,1) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(1,1) -> G(2,1) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(2,1) -> G(2,0) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(2,0) -> G(1,0) (L90圆弧) */
    { 58.00f, 5.00f, RIGHT, 160, 0.0f, true, 9.50f }, /* G(1,0) -> G(1,1)直穿 -> G(1,2) (R90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(1,2) -> G(0,2) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(0,2) -> G(0,3) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(0,3) -> G(1,3) (L90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(1,3) -> G(1,2) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(1,2) -> G(2,2) (R90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(2,2) -> G(2,3) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(2,3) -> G(3,3) 首访D_R (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(3,3) -> G(3,2) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(3,2) -> G(2,2) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(2,2) -> G(2,3) (L90圆弧) */
    { 26.00f, 5.00f, CUSTOM_TURN, 90, 45.0f, true, 11.50f }, /* G(2,3) -> D_R 出九宫格 (R45圆弧) */
    { 24.00f, 4.80f, LEFT, 70, 0.0f, true, 11.50f }, /* D_R -> jog_L_top (L90) */
    { 48.00f, 5.00f, RIGHT, 160, 0.0f, true, 11.50f }, /* jog_L_top -> jog_L_bot (R90, 左侧虚线靠右守实线) */
    { 82.00f, 5.00f, RIGHT, 160, 0.0f, true, 11.50f }, /* jog_L_bot -> v140_bot (R90, 左侧虚线靠右守实线) */
    { 145.00f, 5.00f, LEFT, 160, 0.0f, true, 11.50f }, /* v140_bot -> v140_top (L90, 左侧虚线靠右守实线) */
    { 91.00f, 5.00f, CUSTOM_TURN, 160, -150.0f, false, 0.00f }, /* v140_top -> U0 (L150紧凑枢轴入下环左侧U0->U1) */
    { 1.00f, 0.25f, CUSTOM_TURN, 115, 120.0f, true, 28.50f }, /* U0->U1->U2->U3 局部INS圆弧高速绕下环 (R=28.5, R120直达U2->U3) */
    { 29.00f, 5.00f, CUSTOM_TURN, 120, -6.0f, false, 0.00f }, /* U2->U3 八字中心 (门禁1cm防漏U3, 见斜交叉锁航向ap=5微调-6°对齐U3->L5) */
    { 55.00f, 5.00f, CUSTOM_TURN, 115, -72.0f, false, 0.00f }, /* U3->L5 环岛右上折角 (门禁27cm/脱线33cm, 紧凑枢轴ap=5过-72°尖角防无负压外抛) */
    { 72.00f, 5.00f, CUSTOM_TURN, 110, -72.0f, false, 0.00f }, /* L5->L4->ret_R (纯惯导直冲25cm跨过八字顶边横线, 见顶边长直道即L72上240巡线) */
    { 700.00f, 5.00f, STOP, 160, 0.0f, false, 0.00f }, /* ret_R -> ret_L (720.29cm直道终点T杠停车) */
#elif (ROUTE_SCHEME_SELECT == 6)
    /* SCHEME_NAME: 赛道B · 九宫格248 */
    { 49.00f, 5.00f, CUSTOM_TURN, 160, -45.0f, false, 0.00f }, /* start_mid -> chamf_bot (-45°枢轴) */
    { 23.00f, 4.60f, CUSTOM_TURN, 100, -45.0f, false, 0.00f }, /* chamf_bot -> chamf_top (-45°枢轴) */
    { 72.00f, 5.00f, STRAIGHT, 160, 0.0f, false, 0.00f }, /* chamf_top -> step_L_top -> step_R_top (直冲跨过60cm U型缺口, 保持位姿丢线不减速) */
    { 136.00f, 5.00f, CUSTOM_TURN, 160, 120.0f, false, 0.00f }, /* step_R_top -> R (过60°交叉X, R120枢轴) */
    { 40.00f, 5.00f, CUSTOM_TURN, 130, 120.0f, false, 0.00f }, /* R -> Apex (R120枢轴) */
    { 68.00f, 5.00f, CUSTOM_TURN, 160, 120.0f, false, 0.00f }, /* Apex -> B (过60°交叉X, R120枢轴) */
    { 130.00f, 5.00f, CUSTOM_TURN, 160, -45.0f, true, 11.50f }, /* B -> D_L 入九宫格248 (L45圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(0,0) -> G(1,0) (R90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(1,0) -> G(1,1) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(1,1) -> G(2,1) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(2,1) -> G(2,0) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(2,0) -> G(1,0) (L90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(1,0) -> G(1,1) (R90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(1,1) -> G(0,1) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(0,1) -> G(0,2) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(0,2) -> G(1,2) (L90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(1,2) -> G(1,1) (R90圆弧) */
    { 28.00f, 5.00f, RIGHT, 50, 0.0f, true, 9.50f }, /* G(1,1) -> G(2,1) (R90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(2,1) -> G(2,2) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(2,2) -> G(3,2) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(3,2) -> G(3,1) (L90圆弧) */
    { 28.00f, 5.00f, LEFT, 50, 0.0f, true, 9.50f }, /* G(3,1) -> G(2,1) (L90圆弧) */
    { 58.00f, 5.00f, LEFT, 160, 0.0f, true, 9.50f }, /* G(2,1) -> G(2,2)直穿 -> G(2,3) (L90圆弧) */
    { 26.00f, 5.00f, CUSTOM_TURN, 90, 45.0f, true, 11.50f }, /* G(2,3) -> D_R 出九宫格 (R45圆弧) */
    { 24.00f, 4.80f, LEFT, 70, 0.0f, true, 11.50f }, /* D_R -> jog_L_top (L90) */
    { 48.00f, 5.00f, RIGHT, 160, 0.0f, true, 11.50f }, /* jog_L_top -> jog_L_bot (R90, 左侧虚线靠右守实线) */
    { 82.00f, 5.00f, RIGHT, 160, 0.0f, true, 11.50f }, /* jog_L_bot -> v140_bot (R90, 左侧虚线靠右守实线) */
    { 145.00f, 5.00f, LEFT, 160, 0.0f, true, 11.50f }, /* v140_bot -> v140_top (L90, 左侧虚线靠右守实线) */
    { 91.00f, 5.00f, CUSTOM_TURN, 160, -150.0f, false, 0.00f }, /* v140_top -> U0 (L150紧凑枢轴入下环左侧U0->U1) */
    { 1.00f, 0.25f, CUSTOM_TURN, 115, 120.0f, true, 28.50f }, /* U0->U1->U2->U3 局部INS圆弧高速绕下环 (R=28.5, R120直达U2->U3) */
    { 29.00f, 5.00f, CUSTOM_TURN, 120, -6.0f, false, 0.00f }, /* U2->U3 八字中心 (门禁1cm防漏U3, 见斜交叉锁航向ap=5微调-6°对齐U3->L5) */
    { 55.00f, 5.00f, CUSTOM_TURN, 115, -72.0f, false, 0.00f }, /* U3->L5 环岛右上折角 (门禁27cm/脱线33cm, 紧凑枢轴ap=5过-72°尖角防无负压外抛) */
    { 72.00f, 5.00f, CUSTOM_TURN, 110, -72.0f, false, 0.00f }, /* L5->L4->ret_R (纯惯导直冲25cm跨过八字顶边横线, 见顶边长直道即L72上240巡线) */
    { 700.00f, 5.00f, STOP, 160, 0.0f, false, 0.00f }, /* ret_R -> ret_L (720.29cm直道终点T杠停车) */
#else
#error "ROUTE_SCHEME_SELECT must select a generated finals scheme"
#endif
};
const size_t route_count = sizeof(route) / sizeof(route[0]);
