/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */
/*
 * "Adaptive" power management policy based on coarse_demand
 */

#ifndef MALI_KBASE_PM_ADAPTIVE_H
#define MALI_KBASE_PM_ADAPTIVE_H

struct kbasep_pm_policy_adaptive {
	unsigned int min_ticks;
	unsigned int max_ticks;
};

extern const struct kbase_pm_policy kbase_pm_adaptive_policy_ops;

#endif /* MALI_KBASE_PM_ADAPTIVE_H */
