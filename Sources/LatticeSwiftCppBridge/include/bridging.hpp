// Compatibility header for building without Swift interop.
//
// Uses __has_include to check if the real Swift bridging header is available.
// If available (building with Swift toolchain), include it.
// Otherwise, provide stub definitions.

#ifndef SWIFT_BRIDGING_COMPAT_H
#define SWIFT_BRIDGING_COMPAT_H

#ifdef __cplusplus

// LATTICE_HAS_FRT: whether SWIFT_SHARED_REFERENCE foreign-reference types are
// available. They require iOS 16.4 / macOS 13.3 / tvOS 16.4 / watchOS 9.4. Below
// that floor (iOS 15) the *_ref handle types are compiled as plain Swift value
// types whose inner std::shared_ptr provides the same shared ownership — so the
// existing C++-interop Swift code can drive them without a separate C backend.
//
// Overridable (#ifndef): targets that never cross Swift interop and depend on
// the heap-ref model (e.g. LatticeCAPI) force the FRT layout with
// -DLATTICE_HAS_FRT=1.
//
// Default: the value-type path (0). The FRT path requires the C++ headers to be
// processed with a deployment-min ≥ the FRT floor — but during Swift's C++-interop
// header import, __IPHONE_OS_VERSION_MIN_REQUIRED frequently resolves to the SDK
// default (≥ 16.4) even when the Swift side is built for a lower target (e.g. the
// iOS-15 package floor). That desync makes Swift import the *_ref types as
// foreign references (`@available(iOS 16.4)`) while using them below the floor →
// "'swift_lattice_ref' is only available in iOS 16.4.0 or newer". Defaulting to
// the value-type path (std::shared_ptr-backed, identical ownership, available on
// every OS) makes the bridge back-deploy reliably. Opt into the FRT optimization
// explicitly with -DLATTICE_HAS_FRT=1 only where the deployment-min is guaranteed.
#ifndef LATTICE_HAS_FRT
#  define LATTICE_HAS_FRT 0
#endif  // !defined(LATTICE_HAS_FRT)

#if __has_include(<swift/bridging.hpp>)
    // Real Swift bridging available (macOS Swift Package Manager build)
    #include <swift/bridging.hpp>
#elif __has_include(<swift/bridging>)
    // Real Swift bridging available (Linux Swift toolchain)
    #include <swift/bridging>
#else
    // Stub definitions for non-Swift builds (CMake, etc.)
    #ifndef SWIFT_SHARED_REFERENCE
        #define SWIFT_SHARED_REFERENCE(retain, release)
    #endif
    #ifndef SWIFT_UNSAFE_REFERENCE
        #define SWIFT_UNSAFE_REFERENCE
    #endif
    #ifndef SWIFT_CONFORMS_TO_PROTOCOL
        #define SWIFT_CONFORMS_TO_PROTOCOL(x)
    #endif
    #ifndef SWIFT_NAME
        #define SWIFT_NAME(x)
    #endif
    #ifndef SWIFT_COMPUTED_PROPERTY
        #define SWIFT_COMPUTED_PROPERTY
    #endif
    #ifndef SWIFT_RETURNS_INDEPENDENT_VALUE
        #define SWIFT_RETURNS_INDEPENDENT_VALUE
    #endif
    #ifndef SWIFT_RETURNS_RETAINED
        #define SWIFT_RETURNS_RETAINED
    #endif
    #ifndef SWIFT_RETURNS_UNRETAINED
        #define SWIFT_RETURNS_UNRETAINED
    #endif
#endif

#endif // __cplusplus

#endif // SWIFT_BRIDGING_COMPAT_H
