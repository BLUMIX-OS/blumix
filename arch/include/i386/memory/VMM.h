#ifndef VMM_H
#define VMM_H
#include <stdint.h>
#include <boot/boot.h>
#define PD_SIZE 1024

#ifdef __cplusplus



class VMM_I386{
private:
    alignas(4096) uintptr_t PD[PD_SIZE];
public:
    VMM_I386();
    void map(uintptr_t virt, uintptr_t phys, uintptr_t flags);
    void unmap(uintptr_t virt);

    uintptr_t virt_to_phys(uintptr_t virt);
    uintptr_t allocate_page();

    void activate();
    static VMM_I386* create_user_vmm();
    inline static void enable_paging();

    void destroy();
};

#endif //  __cplusplus

#ifdef __cplusplus
extern "C"
{
#endif

	void vmm_init(const multiboot_info_t *mbi);

#ifdef __cplusplus
}
VMM_I386& getVMM();
#endif
#endif // VMM_H