#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include <linux/sched.h>
#include <linux/gfp.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/time.h>
#include <linux/kthread.h>
#include <linux/mm.h>

#include <asm/uaccess.h>

#define ARR_SIZE 8
typedef struct datatype_t {
    unsigned int array[ARR_SIZE];
} datatype;

static int nr_pages, order, nr_structs_per_page;
static struct page* pages;
static struct datatype_t* dt;

static uint nr_structs = 2000;
module_param(nr_structs, uint, 0644);

static struct task_struct * kthread = NULL;

static unsigned int
my_get_order(unsigned int value)
{
    unsigned int shifts = 0;

    if (!value)
        return 0;

    if (!(value & (value - 1)))
        value--;

    while (value > 0) {
        value >>= 1;
        shifts++;
    }

    return shifts;
}

static int
thread_fn(void * data)
{
  int i, j, k;
  nr_structs_per_page = PAGE_SIZE / sizeof(datatype);
  nr_pages = nr_structs / nr_structs_per_page;
  order = my_get_order(nr_pages);
  pages = alloc_pages(GFP_KERNEL, order);
  if (NULL == pages) {
    printk(KERN_ERR "Failed to allocates pages of order=%d\n", order);
  }

  /* printk(KERN_INFO "Hello from thread %s.\n" */
  /*        "nr_structs=%u\n" */
  /*        "kernel page_size=%lu\n" */
  /*        "size of struct=%u\n" */
  /*        "number of structs per page=%u\n" */
  /*        "number of pages needed=%u\n" */
  /*        "order needed=%u\n", */
  /*        current->comm, nr_structs, PAGE_SIZE, sizeof(datatype), nr_structs_per_page, nr_pages, order); */

  for (i = 0; i < nr_pages; ++i) {
    unsigned long cur_page = PFN_PHYS(page_to_pfn(pages));
    for (j = 0; j < nr_structs_per_page; ++j) {
      unsigned long cur_struct = cur_page + j * sizeof(datatype);
      dt = (struct datatype_t *)__va(cur_struct);
      for (k = 0; k < ARR_SIZE; ++k) {
        dt->array[k] = i*nr_structs_per_page*ARR_SIZE + j*ARR_SIZE + k;
        if (j == 0 && k == 0) {
          /* printk(KERN_INFO "j=0, k=0, dt_array=%u\n", dt->array[k]); */
        }
      }
    }
  }

    while (!kthread_should_stop()) {
        schedule();
    }

    return 0;
}

static int
kernel_memory_init(void)
{
    printk(KERN_INFO "Loaded kernel_memory module\n");

    kthread = kthread_create(thread_fn, NULL, "k_memory");
    if (IS_ERR(kthread)) {
        printk(KERN_ERR "Failed to create kernel thread\n");
        return PTR_ERR(kthread);
    }

    wake_up_process(kthread);

    return 0;
}

static void
kernel_memory_exit(void)
{
  int i,j,k;
  int err = 0;
    kthread_stop(kthread);

  printk(KERN_INFO "Hello from k_memory_exit.\n"
         "nr_structs=%u\n"
         "kernel page_size=%lu\n"
         "size of struct=%u\n"
         "number of structs per page=%u\n"
         "number of pages needed=%u\n"
         "order needed=%u\n",
         nr_structs, PAGE_SIZE, sizeof(datatype), nr_structs_per_page, nr_pages, order);

  for (i = 0; i < nr_pages; ++i) {
    unsigned long cur_page = PFN_PHYS(page_to_pfn(pages));
    for (j = 0; j < nr_structs_per_page; ++j) {
      unsigned long cur_struct = cur_page + j * sizeof(datatype);
      dt = (struct datatype_t *)__va(cur_struct);
      for (k = 0; k < ARR_SIZE; ++k) {
        if (dt->array[k] != (i*nr_structs_per_page*ARR_SIZE + j*ARR_SIZE + k)) {
          err = 1;
          printk(KERN_ERR "Mismatch! Who dares touch my pages!\n"
                          "expected_value=%d\n"
                          "actual_value=%d\n",
                 i * nr_structs_per_page * ARR_SIZE + j * ARR_SIZE + k,
                 dt->array[k]);
        }
      }
    }
  }

  __free_pages(pages, order);

   if (err) {
    printk(KERN_INFO "Error unloading kernel_memory module\n");
   } else {
    printk(KERN_INFO "Succesfully unloaded kernel_memory module\n");
   }
}

module_init(kernel_memory_init);
module_exit(kernel_memory_exit);

MODULE_LICENSE ("GPL");
