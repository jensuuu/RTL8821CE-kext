{ lib, stdenv
, llvmPackages, python3, rcodesign, findutils
, macosx-sdk
, src
, arch ? "x86_64"          # Hackintosh PCIe Wi-Fi => Intel. "arm64" is meaningless here.
, deploymentTarget ? "15.0"
, bundleId ? "com.jensuuu.RTL8821CEwifi"
, adhocSign ? true         # ad-hoc sign the bundle (you still need SIP/kext policy changes or OpenCore)
, allowIncomplete ? false  # don't fail preflight; keep compiling and report everything that breaks
}:

stdenv.mkDerivation {
  pname = "RTL8821CEwifi-kext";
  version = "0.1";
  inherit src;

  nativeBuildInputs = [
    llvmPackages.clang-unwrapped   # unwrapped: the nixpkgs wrapper injects glibc/ELF flags
    llvmPackages.lld               # provides ld64.lld (Mach-O)
    llvmPackages.llvm              # llvm-objdump, llvm-nm, llvm-otool
    python3
    findutils
  ] ++ lib.optional adhocSign rcodesign;

  dontConfigure = true;
  dontFixup = true;   # never let nixpkgs strip/patchelf a Mach-O

  env = {
    SDK = "${macosx-sdk}";
    ARCH = arch;
    DEPLOYMENT_TARGET = deploymentTarget;
    BUNDLE_ID = bundleId;
    ADHOC_SIGN = if adhocSign then "1" else "0";
    ALLOW_INCOMPLETE = if allowIncomplete then "1" else "0";
  };

  buildPhase = ''
    runHook preBuild
    bash ${../scripts/build-kext.sh} "$PWD" "$PWD/build"
    runHook postBuild
  '';

  installPhase = ''
    runHook preInstall
    mkdir -p $out
    cp -r build/RTL8821CEwifi.kext $out/
    cp build/build-report.txt $out/ 2>/dev/null || true
    runHook postInstall
  '';

  meta = {
    description = "RTL8821CE Wi-Fi kext for macOS, cross-compiled with clang + ld64.lld";
    platforms = lib.platforms.linux;
  };
}
