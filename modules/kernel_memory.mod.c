#include <linux/module.h>
#define INCLUDE_VERMAGIC
#include <linux/build-salt.h>
#include <linux/vermagic.h>
#include <linux/compiler.h>

BUILD_SALT;

MODULE_INFO(vermagic, VERMAGIC_STRING);
MODULE_INFO(name, KBUILD_MODNAME);

__visible struct module __this_module
__section(".gnu.linkonce.this_module") = {
	.name = KBUILD_MODNAME,
	.init = init_module,
#ifdef CONFIG_MODULE_UNLOAD
	.exit = cleanup_module,
#endif
	.arch = MODULE_ARCH_INIT,
};

#ifdef CONFIG_RETPOLINE
MODULE_INFO(retpoline, "Y");
#endif

static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0xb92a4e79, "module_layout" },
	{ 0xa9f3e01a, "param_ops_uint" },
	{ 0x3f742b28, "__free_pages" },
	{ 0xe90eba20, "kthread_stop" },
	{ 0xf1640135, "wake_up_process" },
	{ 0x442b0b49, "kthread_create_on_node" },
	{ 0xc5850110, "printk" },
	{ 0x1000e51, "schedule" },
	{ 0xb3f7646e, "kthread_should_stop" },
	{ 0x987c11c7, "__pv_phys_pfn_offset" },
	{ 0x156228ae, "mem_map" },
	{ 0xa301fe6e, "__alloc_pages_nodemask" },
	{ 0xb1ad28e0, "__gnu_mcount_nc" },
};

MODULE_INFO(depends, "");


MODULE_INFO(srcversion, "C14D1B5BE1CB60206874090");
