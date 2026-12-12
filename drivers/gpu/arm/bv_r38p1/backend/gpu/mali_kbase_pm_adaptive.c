// SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note
/*
 * "Adaptive" power management policy based on coarse_demand
 *
 * Dynamically scales shader power-off hysteresis ticks up on
 * KBASE_PM_POLICY_EVENT_TIMER_HIT and down on KBASE_PM_POLICY_EVENT_TIMER_MISS.
 */

#include <mali_kbase.h>
#include <mali_kbase_pm.h>

static bool adaptive_shaders_needed(struct kbase_device *kbdev)
{
	return kbase_pm_is_active(kbdev);
}

static bool adaptive_get_core_active(struct kbase_device *kbdev)
{
	return kbase_pm_is_active(kbdev);
}

static void adaptive_init(struct kbase_device *kbdev)
{
	struct kbasep_pm_tick_timer_state *stt =
		&kbdev->pm.backend.shader_tick_timer;
	struct kbasep_pm_policy_adaptive *data =
		&kbdev->pm.backend.pm_policy_data.adaptive;

	data->min_ticks = max(stt->default_ticks >> 1, 1U);
	data->max_ticks = max(stt->default_ticks * 4U, 8U);
	stt->configured_ticks = stt->default_ticks;
}

static void adaptive_term(struct kbase_device *kbdev)
{
	struct kbasep_pm_tick_timer_state *stt =
		&kbdev->pm.backend.shader_tick_timer;

	stt->configured_ticks = stt->default_ticks;
}

static void adaptive_handle_event(struct kbase_device *kbdev,
				  enum kbase_pm_policy_event event)
{
	struct kbasep_pm_tick_timer_state *stt =
		&kbdev->pm.backend.shader_tick_timer;
	struct kbasep_pm_policy_adaptive *data =
		&kbdev->pm.backend.pm_policy_data.adaptive;

	switch (event) {
	case KBASE_PM_POLICY_EVENT_TIMER_HIT:
		if (stt->configured_ticks < data->max_ticks)
			stt->configured_ticks++;
		break;
	case KBASE_PM_POLICY_EVENT_TIMER_MISS:
		if (stt->configured_ticks > data->min_ticks)
			stt->configured_ticks--;
		break;
	default:
		break;
	}
}

const struct kbase_pm_policy kbase_pm_adaptive_policy_ops = {
	"adaptive",			/* name */
	adaptive_init,			/* init */
	adaptive_term,			/* term */
	adaptive_shaders_needed,	/* shaders_needed */
	adaptive_get_core_active,	/* get_core_active */
	adaptive_handle_event,		/* handle_event */
	KBASE_PM_POLICY_ID_ADAPTIVE,	/* id */
#if MALI_USE_CSF
	COARSE_ON_DEMAND_PM_SCHED_FLAGS,
#endif
};

KBASE_EXPORT_TEST_API(kbase_pm_adaptive_policy_ops);
