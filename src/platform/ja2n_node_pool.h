// JA2 Native Port: free-list node allocator (BACKLOG P-5). Node-based containers that insert and erase the
// same keys every frame (vsurface.cpp SurfaceData: one insert per Lock, one erase per Unlock) recycle their
// nodes here instead of going back to malloc. Behaviour is unchanged; only the allocation source differs.
#pragma once
#include <cstddef>
#include <mutex>
#include <new>
#include <type_traits>

namespace ja2n {
template <class T> struct NodePool {
  using value_type = T;
  NodePool() noexcept {}
  template <class U> NodePool(const NodePool<U> &) noexcept {}
  T *allocate(std::size_t n) {
    if (n != 1) return static_cast<T *>(::operator new(n * sizeof(T)));
    { std::lock_guard<std::mutex> g(lock()); if (Free *f = head()) { head() = f->next; return reinterpret_cast<T *>(f); } }
    return static_cast<T *>(::operator new(sizeof(T) < sizeof(Free) ? sizeof(Free) : sizeof(T)));
  }
  void deallocate(T *p, std::size_t n) noexcept {
    if (n != 1) { ::operator delete(p); return; }
    std::lock_guard<std::mutex> g(lock()); Free *f = reinterpret_cast<Free *>(p); f->next = head(); head() = f;
  }
  template <class U> bool operator==(const NodePool<U> &) const noexcept { return std::is_same<T, U>::value; } // one free list per T
  template <class U> bool operator!=(const NodePool<U> &) const noexcept { return !std::is_same<T, U>::value; }
 private:
  struct Free { Free *next; };
  // never destroyed: global maps may free nodes during static destruction
  static Free *&head() { static Free *h = nullptr; return h; }
  static std::mutex &lock() { static std::mutex *m = new std::mutex; return *m; }
};
} // namespace ja2n
