#ifndef MISSOES_CONTADOR_INSTANCIAS_HPP
#define MISSOES_CONTADOR_INSTANCIAS_HPP

namespace missoes {

template <typename T>
class ContadorInstancias {
public:
    static int vivos() noexcept {
        return vivos_;
    }

    static int criados() noexcept {
        return criados_;
    }

protected:
    ContadorInstancias() noexcept {
        ++vivos_;
        ++criados_;
    }

    ContadorInstancias(const ContadorInstancias&) noexcept {
        ++vivos_;
        ++criados_;
    }

    ~ContadorInstancias() {
        --vivos_;
    }

    ContadorInstancias& operator=(const ContadorInstancias&) = default;

private:
    inline static int vivos_ = 0;
    inline static int criados_ = 0;
};

}  // namespace missoes

#endif
