{ stdenvNoCC, requireFile, xz, gnutar }:

# Fixed-output file you add manually:
#   cp /path/to/MacOSX15_5_sdk_tar.xz /tmp/MacOSX15.5.sdk.tar.xz
#   nix-store --add-fixed sha256 /tmp/MacOSX15.5.sdk.tar.xz
# The basename in the store MUST equal `name` below and the sha256 MUST match.
let
  name = "MacOSX15.5.sdk.tar.xz";
in
stdenvNoCC.mkDerivation {
  pname = "macosx-sdk";
  version = "15.5";

  src = requireFile {
    inherit name;
    # sha256 (flat) of the tarball you uploaded
    hash = "sha256-UJb3MOmTWtvZnUuwgsPGwBwHfZZkBe5K5FcFUhR2My4=";
    message = ''
      The macOS 15.5 SDK is not redistributable, so Nix cannot fetch it.
      Add it to the store with exactly this file name:

        cp /path/to/MacOSX15_5_sdk_tar.xz /tmp/${name}
        nix-store --add-fixed sha256 /tmp/${name}

      (Expected sha256 hex: 5096f730e9935adbd99d4bb082c3c6c01c077d966405ee4ae45705521476332e)
    '';
  };

  nativeBuildInputs = [ xz gnutar ];
  dontConfigure = true;
  dontBuild = true;
  dontFixup = true;

  unpackPhase = ''
    mkdir sdk
    tar -xJf $src -C sdk
  '';

  installPhase = ''
    mkdir -p $out
    mv sdk/MacOSX15.5.sdk/* $out/
  '';
}
