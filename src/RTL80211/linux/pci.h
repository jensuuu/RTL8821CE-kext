/*
 * RTL8821CE macOS port scaffold.
 * Linux PCI core is not available in a macOS kernel extension. The Realtek
 * pci.c transport must be rewritten around IOPCIDevice, IOMemoryMap,
 * IODMACommand and IOInterruptEventSource. The declarations below are only
 * enough to make the missing dependency explicit to the compiler.
 */
#ifndef RTL8821CE_LINUX_PCI_H
#define RTL8821CE_LINUX_PCI_H

#include <IOKit/pci/IOPCIDevice.h>
#include <IOKit/IOTypes.h>
#include <stdint.h>

struct pci_dev {
    IOPCIDevice *ioDevice;
    void *driver_data;
};

struct pci_device_id {
    uint32_t vendor;
    uint32_t device;
    uint32_t subvendor;
    uint32_t subdevice;
    uint32_t class_code;
    uint32_t class_mask;
    unsigned long driver_data;
};

typedef int pci_ers_result_t;
#define PCI_ANY_ID 0xffff
#define PCI_D0 0
#define PCI_D3hot 3
#define PCI_IRQ_LEGACY 0x00000001
#define PCI_IRQ_MSI 0x00000002
#define PCI_IRQ_MSIX 0x00000004

/* Linux PCI-core calls: implementations are intentionally not fabricated. */
int pci_request_regions(struct pci_dev *pdev, const char *name);
void pci_release_regions(struct pci_dev *pdev);
unsigned long pci_resource_len(struct pci_dev *pdev, int bar);
int pci_enable_device(struct pci_dev *pdev);
void pci_disable_device(struct pci_dev *pdev);
void pci_set_master(struct pci_dev *pdev);
void pci_set_drvdata(struct pci_dev *pdev, void *data);
int pci_alloc_irq_vectors(struct pci_dev *pdev, unsigned int min, unsigned int max, unsigned int flags);
void pci_free_irq_vectors(struct pci_dev *pdev);
int pci_enable_wake(struct pci_dev *pdev, int state, int enable);
int pci_set_power_state(struct pci_dev *pdev, int state);
struct pci_dev *pci_upstream_bridge(struct pci_dev *pdev);

#endif /* RTL8821CE_LINUX_PCI_H */
