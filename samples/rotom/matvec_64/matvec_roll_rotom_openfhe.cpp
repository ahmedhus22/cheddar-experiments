
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <vector>
#include "openfhe/pke/openfhe.h"  // from @openfhe

using namespace lbcrypto;
using CiphertextT = Ciphertext<DCRTPoly>;
using ConstCiphertextT = ConstCiphertext<DCRTPoly>;
using CCParamsT = CCParams<CryptoContextCKKSRNS>;
using CryptoContextT = CryptoContext<DCRTPoly>;
using EvalKeyT = EvalKey<DCRTPoly>;
using PlaintextT = Plaintext;
using PrivateKeyT = PrivateKey<DCRTPoly>;
using PublicKeyT = PublicKey<DCRTPoly>;

// Assumes a little-endian target.
template <typename T>
std::vector<T> load_resource(const std::string& path, size_t size) {
  std::ifstream file(path, std::ios::binary);
  if (!file.is_open()) {
    std::cerr << "Failed to open file: " << path << std::endl;
    std::abort();
  }
  std::vector<T> data(size);
  file.read(reinterpret_cast<char*>(data.data()), size * sizeof(T));
  if (!file) {
    std::cerr << "Failed to read expected number of bytes from: " << path << std::endl;
    std::abort();
  }
  return data;
}

// Specialization for bool to avoid std::vector<bool>::data() compilation failure.
template <>
inline std::vector<bool> load_resource<bool>(const std::string& path, size_t size) {
  std::ifstream file(path, std::ios::binary);
  if (!file.is_open()) {
    std::cerr << "Failed to open file: " << path << std::endl;
    std::abort();
  }
  std::vector<char> temp(size);
  file.read(temp.data(), size);
  if (!file) {
    std::cerr << "Failed to read expected number of bytes from: " << path << std::endl;
    std::abort();
  }
  std::vector<bool> data(size);
  for (size_t i = 0; i < size; ++i) {
    data[i] = temp[i] != 0;
  }
  return data;
}

std::vector<float> _assign_layout_3500904802717756403(std::vector<float> v0) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<float> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<float> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    float v10 = v0[v9 + 64 * (0)];
    v6[v9 + 64 * (0)] = v10;
  }
  return v6;
}
std::vector<Plaintext> matvec_roll__preprocessing(CryptoContextT cc, std::vector<float> v0) {
  [[maybe_unused]] size_t v1 = 0;
  [[maybe_unused]] size_t v2 = 1;
  [[maybe_unused]] size_t v3 = 2;
  [[maybe_unused]] size_t v4 = 3;
  [[maybe_unused]] size_t v5 = 4;
  [[maybe_unused]] size_t v6 = 5;
  [[maybe_unused]] size_t v7 = 6;
  [[maybe_unused]] size_t v8 = 7;
  [[maybe_unused]] size_t v9 = 8;
  [[maybe_unused]] size_t v10 = 9;
  [[maybe_unused]] size_t v11 = 10;
  [[maybe_unused]] size_t v12 = 11;
  [[maybe_unused]] size_t v13 = 12;
  [[maybe_unused]] size_t v14 = 13;
  [[maybe_unused]] size_t v15 = 14;
  [[maybe_unused]] size_t v16 = 15;
  [[maybe_unused]] size_t v17 = 16;
  [[maybe_unused]] size_t v18 = 17;
  [[maybe_unused]] size_t v19 = 18;
  [[maybe_unused]] size_t v20 = 19;
  [[maybe_unused]] size_t v21 = 20;
  [[maybe_unused]] size_t v22 = 21;
  [[maybe_unused]] size_t v23 = 22;
  [[maybe_unused]] size_t v24 = 23;
  [[maybe_unused]] size_t v25 = 24;
  [[maybe_unused]] size_t v26 = 25;
  [[maybe_unused]] size_t v27 = 26;
  [[maybe_unused]] size_t v28 = 27;
  [[maybe_unused]] size_t v29 = 28;
  [[maybe_unused]] size_t v30 = 29;
  [[maybe_unused]] size_t v31 = 30;
  [[maybe_unused]] size_t v32 = 31;
  [[maybe_unused]] size_t v33 = 32;
  [[maybe_unused]] size_t v34 = 33;
  [[maybe_unused]] size_t v35 = 34;
  [[maybe_unused]] size_t v36 = 35;
  [[maybe_unused]] size_t v37 = 36;
  [[maybe_unused]] size_t v38 = 37;
  [[maybe_unused]] size_t v39 = 38;
  [[maybe_unused]] size_t v40 = 39;
  [[maybe_unused]] size_t v41 = 40;
  [[maybe_unused]] size_t v42 = 41;
  [[maybe_unused]] size_t v43 = 42;
  [[maybe_unused]] size_t v44 = 43;
  [[maybe_unused]] size_t v45 = 44;
  [[maybe_unused]] size_t v46 = 45;
  [[maybe_unused]] size_t v47 = 46;
  [[maybe_unused]] size_t v48 = 47;
  [[maybe_unused]] size_t v49 = 48;
  [[maybe_unused]] size_t v50 = 49;
  [[maybe_unused]] size_t v51 = 50;
  [[maybe_unused]] size_t v52 = 51;
  [[maybe_unused]] size_t v53 = 52;
  [[maybe_unused]] size_t v54 = 53;
  [[maybe_unused]] size_t v55 = 54;
  [[maybe_unused]] size_t v56 = 55;
  [[maybe_unused]] size_t v57 = 56;
  [[maybe_unused]] size_t v58 = 57;
  [[maybe_unused]] size_t v59 = 58;
  [[maybe_unused]] size_t v60 = 59;
  [[maybe_unused]] size_t v61 = 60;
  [[maybe_unused]] size_t v62 = 61;
  [[maybe_unused]] size_t v63 = 62;
  [[maybe_unused]] size_t v64 = 63;
  std::vector<Plaintext> v65(64);
  std::vector<float> v66(1 * 64);
  for (int64_t v66_i0 = 0; v66_i0 < 1; ++v66_i0) {
    for (int64_t v66_i1 = 0; v66_i1 < 64; ++v66_i1) {
      v66[v66_i1 + 64 * (v66_i0)] = v0[0 + v66_i1 * 1 + 64 * (0 + v66_i0 * 1)];
    }
  }
  std::vector<float> v67(1 * 64);
  for (int64_t v67_i0 = 0; v67_i0 < 1; ++v67_i0) {
    for (int64_t v67_i1 = 0; v67_i1 < 64; ++v67_i1) {
      v67[v67_i1 + 64 * (v67_i0)] = v0[0 + v67_i1 * 1 + 64 * (1 + v67_i0 * 1)];
    }
  }
  std::vector<float> v68(1 * 64);
  for (int64_t v68_i0 = 0; v68_i0 < 1; ++v68_i0) {
    for (int64_t v68_i1 = 0; v68_i1 < 64; ++v68_i1) {
      v68[v68_i1 + 64 * (v68_i0)] = v0[0 + v68_i1 * 1 + 64 * (2 + v68_i0 * 1)];
    }
  }
  std::vector<float> v69(1 * 64);
  for (int64_t v69_i0 = 0; v69_i0 < 1; ++v69_i0) {
    for (int64_t v69_i1 = 0; v69_i1 < 64; ++v69_i1) {
      v69[v69_i1 + 64 * (v69_i0)] = v0[0 + v69_i1 * 1 + 64 * (3 + v69_i0 * 1)];
    }
  }
  std::vector<float> v70(1 * 64);
  for (int64_t v70_i0 = 0; v70_i0 < 1; ++v70_i0) {
    for (int64_t v70_i1 = 0; v70_i1 < 64; ++v70_i1) {
      v70[v70_i1 + 64 * (v70_i0)] = v0[0 + v70_i1 * 1 + 64 * (4 + v70_i0 * 1)];
    }
  }
  std::vector<float> v71(1 * 64);
  for (int64_t v71_i0 = 0; v71_i0 < 1; ++v71_i0) {
    for (int64_t v71_i1 = 0; v71_i1 < 64; ++v71_i1) {
      v71[v71_i1 + 64 * (v71_i0)] = v0[0 + v71_i1 * 1 + 64 * (5 + v71_i0 * 1)];
    }
  }
  std::vector<float> v72(1 * 64);
  for (int64_t v72_i0 = 0; v72_i0 < 1; ++v72_i0) {
    for (int64_t v72_i1 = 0; v72_i1 < 64; ++v72_i1) {
      v72[v72_i1 + 64 * (v72_i0)] = v0[0 + v72_i1 * 1 + 64 * (6 + v72_i0 * 1)];
    }
  }
  std::vector<float> v73(1 * 64);
  for (int64_t v73_i0 = 0; v73_i0 < 1; ++v73_i0) {
    for (int64_t v73_i1 = 0; v73_i1 < 64; ++v73_i1) {
      v73[v73_i1 + 64 * (v73_i0)] = v0[0 + v73_i1 * 1 + 64 * (7 + v73_i0 * 1)];
    }
  }
  std::vector<float> v74(1 * 64);
  for (int64_t v74_i0 = 0; v74_i0 < 1; ++v74_i0) {
    for (int64_t v74_i1 = 0; v74_i1 < 64; ++v74_i1) {
      v74[v74_i1 + 64 * (v74_i0)] = v0[0 + v74_i1 * 1 + 64 * (8 + v74_i0 * 1)];
    }
  }
  std::vector<float> v75(1 * 64);
  for (int64_t v75_i0 = 0; v75_i0 < 1; ++v75_i0) {
    for (int64_t v75_i1 = 0; v75_i1 < 64; ++v75_i1) {
      v75[v75_i1 + 64 * (v75_i0)] = v0[0 + v75_i1 * 1 + 64 * (9 + v75_i0 * 1)];
    }
  }
  std::vector<float> v76(1 * 64);
  for (int64_t v76_i0 = 0; v76_i0 < 1; ++v76_i0) {
    for (int64_t v76_i1 = 0; v76_i1 < 64; ++v76_i1) {
      v76[v76_i1 + 64 * (v76_i0)] = v0[0 + v76_i1 * 1 + 64 * (10 + v76_i0 * 1)];
    }
  }
  std::vector<float> v77(1 * 64);
  for (int64_t v77_i0 = 0; v77_i0 < 1; ++v77_i0) {
    for (int64_t v77_i1 = 0; v77_i1 < 64; ++v77_i1) {
      v77[v77_i1 + 64 * (v77_i0)] = v0[0 + v77_i1 * 1 + 64 * (11 + v77_i0 * 1)];
    }
  }
  std::vector<float> v78(1 * 64);
  for (int64_t v78_i0 = 0; v78_i0 < 1; ++v78_i0) {
    for (int64_t v78_i1 = 0; v78_i1 < 64; ++v78_i1) {
      v78[v78_i1 + 64 * (v78_i0)] = v0[0 + v78_i1 * 1 + 64 * (12 + v78_i0 * 1)];
    }
  }
  std::vector<float> v79(1 * 64);
  for (int64_t v79_i0 = 0; v79_i0 < 1; ++v79_i0) {
    for (int64_t v79_i1 = 0; v79_i1 < 64; ++v79_i1) {
      v79[v79_i1 + 64 * (v79_i0)] = v0[0 + v79_i1 * 1 + 64 * (13 + v79_i0 * 1)];
    }
  }
  std::vector<float> v80(1 * 64);
  for (int64_t v80_i0 = 0; v80_i0 < 1; ++v80_i0) {
    for (int64_t v80_i1 = 0; v80_i1 < 64; ++v80_i1) {
      v80[v80_i1 + 64 * (v80_i0)] = v0[0 + v80_i1 * 1 + 64 * (14 + v80_i0 * 1)];
    }
  }
  std::vector<float> v81(1 * 64);
  for (int64_t v81_i0 = 0; v81_i0 < 1; ++v81_i0) {
    for (int64_t v81_i1 = 0; v81_i1 < 64; ++v81_i1) {
      v81[v81_i1 + 64 * (v81_i0)] = v0[0 + v81_i1 * 1 + 64 * (15 + v81_i0 * 1)];
    }
  }
  std::vector<float> v82(1 * 64);
  for (int64_t v82_i0 = 0; v82_i0 < 1; ++v82_i0) {
    for (int64_t v82_i1 = 0; v82_i1 < 64; ++v82_i1) {
      v82[v82_i1 + 64 * (v82_i0)] = v0[0 + v82_i1 * 1 + 64 * (16 + v82_i0 * 1)];
    }
  }
  std::vector<float> v83(1 * 64);
  for (int64_t v83_i0 = 0; v83_i0 < 1; ++v83_i0) {
    for (int64_t v83_i1 = 0; v83_i1 < 64; ++v83_i1) {
      v83[v83_i1 + 64 * (v83_i0)] = v0[0 + v83_i1 * 1 + 64 * (17 + v83_i0 * 1)];
    }
  }
  std::vector<float> v84(1 * 64);
  for (int64_t v84_i0 = 0; v84_i0 < 1; ++v84_i0) {
    for (int64_t v84_i1 = 0; v84_i1 < 64; ++v84_i1) {
      v84[v84_i1 + 64 * (v84_i0)] = v0[0 + v84_i1 * 1 + 64 * (18 + v84_i0 * 1)];
    }
  }
  std::vector<float> v85(1 * 64);
  for (int64_t v85_i0 = 0; v85_i0 < 1; ++v85_i0) {
    for (int64_t v85_i1 = 0; v85_i1 < 64; ++v85_i1) {
      v85[v85_i1 + 64 * (v85_i0)] = v0[0 + v85_i1 * 1 + 64 * (19 + v85_i0 * 1)];
    }
  }
  std::vector<float> v86(1 * 64);
  for (int64_t v86_i0 = 0; v86_i0 < 1; ++v86_i0) {
    for (int64_t v86_i1 = 0; v86_i1 < 64; ++v86_i1) {
      v86[v86_i1 + 64 * (v86_i0)] = v0[0 + v86_i1 * 1 + 64 * (20 + v86_i0 * 1)];
    }
  }
  std::vector<float> v87(1 * 64);
  for (int64_t v87_i0 = 0; v87_i0 < 1; ++v87_i0) {
    for (int64_t v87_i1 = 0; v87_i1 < 64; ++v87_i1) {
      v87[v87_i1 + 64 * (v87_i0)] = v0[0 + v87_i1 * 1 + 64 * (21 + v87_i0 * 1)];
    }
  }
  std::vector<float> v88(1 * 64);
  for (int64_t v88_i0 = 0; v88_i0 < 1; ++v88_i0) {
    for (int64_t v88_i1 = 0; v88_i1 < 64; ++v88_i1) {
      v88[v88_i1 + 64 * (v88_i0)] = v0[0 + v88_i1 * 1 + 64 * (22 + v88_i0 * 1)];
    }
  }
  std::vector<float> v89(1 * 64);
  for (int64_t v89_i0 = 0; v89_i0 < 1; ++v89_i0) {
    for (int64_t v89_i1 = 0; v89_i1 < 64; ++v89_i1) {
      v89[v89_i1 + 64 * (v89_i0)] = v0[0 + v89_i1 * 1 + 64 * (23 + v89_i0 * 1)];
    }
  }
  std::vector<float> v90(1 * 64);
  for (int64_t v90_i0 = 0; v90_i0 < 1; ++v90_i0) {
    for (int64_t v90_i1 = 0; v90_i1 < 64; ++v90_i1) {
      v90[v90_i1 + 64 * (v90_i0)] = v0[0 + v90_i1 * 1 + 64 * (24 + v90_i0 * 1)];
    }
  }
  std::vector<float> v91(1 * 64);
  for (int64_t v91_i0 = 0; v91_i0 < 1; ++v91_i0) {
    for (int64_t v91_i1 = 0; v91_i1 < 64; ++v91_i1) {
      v91[v91_i1 + 64 * (v91_i0)] = v0[0 + v91_i1 * 1 + 64 * (25 + v91_i0 * 1)];
    }
  }
  std::vector<float> v92(1 * 64);
  for (int64_t v92_i0 = 0; v92_i0 < 1; ++v92_i0) {
    for (int64_t v92_i1 = 0; v92_i1 < 64; ++v92_i1) {
      v92[v92_i1 + 64 * (v92_i0)] = v0[0 + v92_i1 * 1 + 64 * (26 + v92_i0 * 1)];
    }
  }
  std::vector<float> v93(1 * 64);
  for (int64_t v93_i0 = 0; v93_i0 < 1; ++v93_i0) {
    for (int64_t v93_i1 = 0; v93_i1 < 64; ++v93_i1) {
      v93[v93_i1 + 64 * (v93_i0)] = v0[0 + v93_i1 * 1 + 64 * (27 + v93_i0 * 1)];
    }
  }
  std::vector<float> v94(1 * 64);
  for (int64_t v94_i0 = 0; v94_i0 < 1; ++v94_i0) {
    for (int64_t v94_i1 = 0; v94_i1 < 64; ++v94_i1) {
      v94[v94_i1 + 64 * (v94_i0)] = v0[0 + v94_i1 * 1 + 64 * (28 + v94_i0 * 1)];
    }
  }
  std::vector<float> v95(1 * 64);
  for (int64_t v95_i0 = 0; v95_i0 < 1; ++v95_i0) {
    for (int64_t v95_i1 = 0; v95_i1 < 64; ++v95_i1) {
      v95[v95_i1 + 64 * (v95_i0)] = v0[0 + v95_i1 * 1 + 64 * (29 + v95_i0 * 1)];
    }
  }
  std::vector<float> v96(1 * 64);
  for (int64_t v96_i0 = 0; v96_i0 < 1; ++v96_i0) {
    for (int64_t v96_i1 = 0; v96_i1 < 64; ++v96_i1) {
      v96[v96_i1 + 64 * (v96_i0)] = v0[0 + v96_i1 * 1 + 64 * (30 + v96_i0 * 1)];
    }
  }
  std::vector<float> v97(1 * 64);
  for (int64_t v97_i0 = 0; v97_i0 < 1; ++v97_i0) {
    for (int64_t v97_i1 = 0; v97_i1 < 64; ++v97_i1) {
      v97[v97_i1 + 64 * (v97_i0)] = v0[0 + v97_i1 * 1 + 64 * (31 + v97_i0 * 1)];
    }
  }
  std::vector<float> v98(1 * 64);
  for (int64_t v98_i0 = 0; v98_i0 < 1; ++v98_i0) {
    for (int64_t v98_i1 = 0; v98_i1 < 64; ++v98_i1) {
      v98[v98_i1 + 64 * (v98_i0)] = v0[0 + v98_i1 * 1 + 64 * (32 + v98_i0 * 1)];
    }
  }
  std::vector<float> v99(1 * 64);
  for (int64_t v99_i0 = 0; v99_i0 < 1; ++v99_i0) {
    for (int64_t v99_i1 = 0; v99_i1 < 64; ++v99_i1) {
      v99[v99_i1 + 64 * (v99_i0)] = v0[0 + v99_i1 * 1 + 64 * (33 + v99_i0 * 1)];
    }
  }
  std::vector<float> v100(1 * 64);
  for (int64_t v100_i0 = 0; v100_i0 < 1; ++v100_i0) {
    for (int64_t v100_i1 = 0; v100_i1 < 64; ++v100_i1) {
      v100[v100_i1 + 64 * (v100_i0)] = v0[0 + v100_i1 * 1 + 64 * (34 + v100_i0 * 1)];
    }
  }
  std::vector<float> v101(1 * 64);
  for (int64_t v101_i0 = 0; v101_i0 < 1; ++v101_i0) {
    for (int64_t v101_i1 = 0; v101_i1 < 64; ++v101_i1) {
      v101[v101_i1 + 64 * (v101_i0)] = v0[0 + v101_i1 * 1 + 64 * (35 + v101_i0 * 1)];
    }
  }
  std::vector<float> v102(1 * 64);
  for (int64_t v102_i0 = 0; v102_i0 < 1; ++v102_i0) {
    for (int64_t v102_i1 = 0; v102_i1 < 64; ++v102_i1) {
      v102[v102_i1 + 64 * (v102_i0)] = v0[0 + v102_i1 * 1 + 64 * (36 + v102_i0 * 1)];
    }
  }
  std::vector<float> v103(1 * 64);
  for (int64_t v103_i0 = 0; v103_i0 < 1; ++v103_i0) {
    for (int64_t v103_i1 = 0; v103_i1 < 64; ++v103_i1) {
      v103[v103_i1 + 64 * (v103_i0)] = v0[0 + v103_i1 * 1 + 64 * (37 + v103_i0 * 1)];
    }
  }
  std::vector<float> v104(1 * 64);
  for (int64_t v104_i0 = 0; v104_i0 < 1; ++v104_i0) {
    for (int64_t v104_i1 = 0; v104_i1 < 64; ++v104_i1) {
      v104[v104_i1 + 64 * (v104_i0)] = v0[0 + v104_i1 * 1 + 64 * (38 + v104_i0 * 1)];
    }
  }
  std::vector<float> v105(1 * 64);
  for (int64_t v105_i0 = 0; v105_i0 < 1; ++v105_i0) {
    for (int64_t v105_i1 = 0; v105_i1 < 64; ++v105_i1) {
      v105[v105_i1 + 64 * (v105_i0)] = v0[0 + v105_i1 * 1 + 64 * (39 + v105_i0 * 1)];
    }
  }
  std::vector<float> v106(1 * 64);
  for (int64_t v106_i0 = 0; v106_i0 < 1; ++v106_i0) {
    for (int64_t v106_i1 = 0; v106_i1 < 64; ++v106_i1) {
      v106[v106_i1 + 64 * (v106_i0)] = v0[0 + v106_i1 * 1 + 64 * (40 + v106_i0 * 1)];
    }
  }
  std::vector<float> v107(1 * 64);
  for (int64_t v107_i0 = 0; v107_i0 < 1; ++v107_i0) {
    for (int64_t v107_i1 = 0; v107_i1 < 64; ++v107_i1) {
      v107[v107_i1 + 64 * (v107_i0)] = v0[0 + v107_i1 * 1 + 64 * (41 + v107_i0 * 1)];
    }
  }
  std::vector<float> v108(1 * 64);
  for (int64_t v108_i0 = 0; v108_i0 < 1; ++v108_i0) {
    for (int64_t v108_i1 = 0; v108_i1 < 64; ++v108_i1) {
      v108[v108_i1 + 64 * (v108_i0)] = v0[0 + v108_i1 * 1 + 64 * (42 + v108_i0 * 1)];
    }
  }
  std::vector<float> v109(1 * 64);
  for (int64_t v109_i0 = 0; v109_i0 < 1; ++v109_i0) {
    for (int64_t v109_i1 = 0; v109_i1 < 64; ++v109_i1) {
      v109[v109_i1 + 64 * (v109_i0)] = v0[0 + v109_i1 * 1 + 64 * (43 + v109_i0 * 1)];
    }
  }
  std::vector<float> v110(1 * 64);
  for (int64_t v110_i0 = 0; v110_i0 < 1; ++v110_i0) {
    for (int64_t v110_i1 = 0; v110_i1 < 64; ++v110_i1) {
      v110[v110_i1 + 64 * (v110_i0)] = v0[0 + v110_i1 * 1 + 64 * (44 + v110_i0 * 1)];
    }
  }
  std::vector<float> v111(1 * 64);
  for (int64_t v111_i0 = 0; v111_i0 < 1; ++v111_i0) {
    for (int64_t v111_i1 = 0; v111_i1 < 64; ++v111_i1) {
      v111[v111_i1 + 64 * (v111_i0)] = v0[0 + v111_i1 * 1 + 64 * (45 + v111_i0 * 1)];
    }
  }
  std::vector<float> v112(1 * 64);
  for (int64_t v112_i0 = 0; v112_i0 < 1; ++v112_i0) {
    for (int64_t v112_i1 = 0; v112_i1 < 64; ++v112_i1) {
      v112[v112_i1 + 64 * (v112_i0)] = v0[0 + v112_i1 * 1 + 64 * (46 + v112_i0 * 1)];
    }
  }
  std::vector<float> v113(1 * 64);
  for (int64_t v113_i0 = 0; v113_i0 < 1; ++v113_i0) {
    for (int64_t v113_i1 = 0; v113_i1 < 64; ++v113_i1) {
      v113[v113_i1 + 64 * (v113_i0)] = v0[0 + v113_i1 * 1 + 64 * (47 + v113_i0 * 1)];
    }
  }
  std::vector<float> v114(1 * 64);
  for (int64_t v114_i0 = 0; v114_i0 < 1; ++v114_i0) {
    for (int64_t v114_i1 = 0; v114_i1 < 64; ++v114_i1) {
      v114[v114_i1 + 64 * (v114_i0)] = v0[0 + v114_i1 * 1 + 64 * (48 + v114_i0 * 1)];
    }
  }
  std::vector<float> v115(1 * 64);
  for (int64_t v115_i0 = 0; v115_i0 < 1; ++v115_i0) {
    for (int64_t v115_i1 = 0; v115_i1 < 64; ++v115_i1) {
      v115[v115_i1 + 64 * (v115_i0)] = v0[0 + v115_i1 * 1 + 64 * (49 + v115_i0 * 1)];
    }
  }
  std::vector<float> v116(1 * 64);
  for (int64_t v116_i0 = 0; v116_i0 < 1; ++v116_i0) {
    for (int64_t v116_i1 = 0; v116_i1 < 64; ++v116_i1) {
      v116[v116_i1 + 64 * (v116_i0)] = v0[0 + v116_i1 * 1 + 64 * (50 + v116_i0 * 1)];
    }
  }
  std::vector<float> v117(1 * 64);
  for (int64_t v117_i0 = 0; v117_i0 < 1; ++v117_i0) {
    for (int64_t v117_i1 = 0; v117_i1 < 64; ++v117_i1) {
      v117[v117_i1 + 64 * (v117_i0)] = v0[0 + v117_i1 * 1 + 64 * (51 + v117_i0 * 1)];
    }
  }
  std::vector<float> v118(1 * 64);
  for (int64_t v118_i0 = 0; v118_i0 < 1; ++v118_i0) {
    for (int64_t v118_i1 = 0; v118_i1 < 64; ++v118_i1) {
      v118[v118_i1 + 64 * (v118_i0)] = v0[0 + v118_i1 * 1 + 64 * (52 + v118_i0 * 1)];
    }
  }
  std::vector<float> v119(1 * 64);
  for (int64_t v119_i0 = 0; v119_i0 < 1; ++v119_i0) {
    for (int64_t v119_i1 = 0; v119_i1 < 64; ++v119_i1) {
      v119[v119_i1 + 64 * (v119_i0)] = v0[0 + v119_i1 * 1 + 64 * (53 + v119_i0 * 1)];
    }
  }
  std::vector<float> v120(1 * 64);
  for (int64_t v120_i0 = 0; v120_i0 < 1; ++v120_i0) {
    for (int64_t v120_i1 = 0; v120_i1 < 64; ++v120_i1) {
      v120[v120_i1 + 64 * (v120_i0)] = v0[0 + v120_i1 * 1 + 64 * (54 + v120_i0 * 1)];
    }
  }
  std::vector<float> v121(1 * 64);
  for (int64_t v121_i0 = 0; v121_i0 < 1; ++v121_i0) {
    for (int64_t v121_i1 = 0; v121_i1 < 64; ++v121_i1) {
      v121[v121_i1 + 64 * (v121_i0)] = v0[0 + v121_i1 * 1 + 64 * (55 + v121_i0 * 1)];
    }
  }
  std::vector<float> v122(1 * 64);
  for (int64_t v122_i0 = 0; v122_i0 < 1; ++v122_i0) {
    for (int64_t v122_i1 = 0; v122_i1 < 64; ++v122_i1) {
      v122[v122_i1 + 64 * (v122_i0)] = v0[0 + v122_i1 * 1 + 64 * (56 + v122_i0 * 1)];
    }
  }
  std::vector<float> v123(1 * 64);
  for (int64_t v123_i0 = 0; v123_i0 < 1; ++v123_i0) {
    for (int64_t v123_i1 = 0; v123_i1 < 64; ++v123_i1) {
      v123[v123_i1 + 64 * (v123_i0)] = v0[0 + v123_i1 * 1 + 64 * (57 + v123_i0 * 1)];
    }
  }
  std::vector<float> v124(1 * 64);
  for (int64_t v124_i0 = 0; v124_i0 < 1; ++v124_i0) {
    for (int64_t v124_i1 = 0; v124_i1 < 64; ++v124_i1) {
      v124[v124_i1 + 64 * (v124_i0)] = v0[0 + v124_i1 * 1 + 64 * (58 + v124_i0 * 1)];
    }
  }
  std::vector<float> v125(1 * 64);
  for (int64_t v125_i0 = 0; v125_i0 < 1; ++v125_i0) {
    for (int64_t v125_i1 = 0; v125_i1 < 64; ++v125_i1) {
      v125[v125_i1 + 64 * (v125_i0)] = v0[0 + v125_i1 * 1 + 64 * (59 + v125_i0 * 1)];
    }
  }
  std::vector<float> v126(1 * 64);
  for (int64_t v126_i0 = 0; v126_i0 < 1; ++v126_i0) {
    for (int64_t v126_i1 = 0; v126_i1 < 64; ++v126_i1) {
      v126[v126_i1 + 64 * (v126_i0)] = v0[0 + v126_i1 * 1 + 64 * (60 + v126_i0 * 1)];
    }
  }
  std::vector<float> v127(1 * 64);
  for (int64_t v127_i0 = 0; v127_i0 < 1; ++v127_i0) {
    for (int64_t v127_i1 = 0; v127_i1 < 64; ++v127_i1) {
      v127[v127_i1 + 64 * (v127_i0)] = v0[0 + v127_i1 * 1 + 64 * (61 + v127_i0 * 1)];
    }
  }
  std::vector<float> v128(1 * 64);
  for (int64_t v128_i0 = 0; v128_i0 < 1; ++v128_i0) {
    for (int64_t v128_i1 = 0; v128_i1 < 64; ++v128_i1) {
      v128[v128_i1 + 64 * (v128_i0)] = v0[0 + v128_i1 * 1 + 64 * (62 + v128_i0 * 1)];
    }
  }
  std::vector<float> v129(1 * 64);
  for (int64_t v129_i0 = 0; v129_i0 < 1; ++v129_i0) {
    for (int64_t v129_i1 = 0; v129_i1 < 64; ++v129_i1) {
      v129[v129_i1 + 64 * (v129_i0)] = v0[0 + v129_i1 * 1 + 64 * (63 + v129_i0 * 1)];
    }
  }
  const auto& v130 = _assign_layout_3500904802717756403(v66);
  const auto& v131 = _assign_layout_3500904802717756403(v67);
  const auto& v132 = _assign_layout_3500904802717756403(v68);
  const auto& v133 = _assign_layout_3500904802717756403(v69);
  const auto& v134 = _assign_layout_3500904802717756403(v70);
  const auto& v135 = _assign_layout_3500904802717756403(v71);
  const auto& v136 = _assign_layout_3500904802717756403(v72);
  const auto& v137 = _assign_layout_3500904802717756403(v73);
  const auto& v138 = _assign_layout_3500904802717756403(v74);
  const auto& v139 = _assign_layout_3500904802717756403(v75);
  const auto& v140 = _assign_layout_3500904802717756403(v76);
  const auto& v141 = _assign_layout_3500904802717756403(v77);
  const auto& v142 = _assign_layout_3500904802717756403(v78);
  const auto& v143 = _assign_layout_3500904802717756403(v79);
  const auto& v144 = _assign_layout_3500904802717756403(v80);
  const auto& v145 = _assign_layout_3500904802717756403(v81);
  const auto& v146 = _assign_layout_3500904802717756403(v82);
  const auto& v147 = _assign_layout_3500904802717756403(v83);
  const auto& v148 = _assign_layout_3500904802717756403(v84);
  const auto& v149 = _assign_layout_3500904802717756403(v85);
  const auto& v150 = _assign_layout_3500904802717756403(v86);
  const auto& v151 = _assign_layout_3500904802717756403(v87);
  const auto& v152 = _assign_layout_3500904802717756403(v88);
  const auto& v153 = _assign_layout_3500904802717756403(v89);
  const auto& v154 = _assign_layout_3500904802717756403(v90);
  const auto& v155 = _assign_layout_3500904802717756403(v91);
  const auto& v156 = _assign_layout_3500904802717756403(v92);
  const auto& v157 = _assign_layout_3500904802717756403(v93);
  const auto& v158 = _assign_layout_3500904802717756403(v94);
  const auto& v159 = _assign_layout_3500904802717756403(v95);
  const auto& v160 = _assign_layout_3500904802717756403(v96);
  const auto& v161 = _assign_layout_3500904802717756403(v97);
  const auto& v162 = _assign_layout_3500904802717756403(v98);
  const auto& v163 = _assign_layout_3500904802717756403(v99);
  const auto& v164 = _assign_layout_3500904802717756403(v100);
  const auto& v165 = _assign_layout_3500904802717756403(v101);
  const auto& v166 = _assign_layout_3500904802717756403(v102);
  const auto& v167 = _assign_layout_3500904802717756403(v103);
  const auto& v168 = _assign_layout_3500904802717756403(v104);
  const auto& v169 = _assign_layout_3500904802717756403(v105);
  const auto& v170 = _assign_layout_3500904802717756403(v106);
  const auto& v171 = _assign_layout_3500904802717756403(v107);
  const auto& v172 = _assign_layout_3500904802717756403(v108);
  const auto& v173 = _assign_layout_3500904802717756403(v109);
  const auto& v174 = _assign_layout_3500904802717756403(v110);
  const auto& v175 = _assign_layout_3500904802717756403(v111);
  const auto& v176 = _assign_layout_3500904802717756403(v112);
  const auto& v177 = _assign_layout_3500904802717756403(v113);
  const auto& v178 = _assign_layout_3500904802717756403(v114);
  const auto& v179 = _assign_layout_3500904802717756403(v115);
  const auto& v180 = _assign_layout_3500904802717756403(v116);
  const auto& v181 = _assign_layout_3500904802717756403(v117);
  const auto& v182 = _assign_layout_3500904802717756403(v118);
  const auto& v183 = _assign_layout_3500904802717756403(v119);
  const auto& v184 = _assign_layout_3500904802717756403(v120);
  const auto& v185 = _assign_layout_3500904802717756403(v121);
  const auto& v186 = _assign_layout_3500904802717756403(v122);
  const auto& v187 = _assign_layout_3500904802717756403(v123);
  const auto& v188 = _assign_layout_3500904802717756403(v124);
  const auto& v189 = _assign_layout_3500904802717756403(v125);
  const auto& v190 = _assign_layout_3500904802717756403(v126);
  const auto& v191 = _assign_layout_3500904802717756403(v127);
  const auto& v192 = _assign_layout_3500904802717756403(v128);
  const auto& v193 = _assign_layout_3500904802717756403(v129);
  std::vector<float> v194(1 * 64);
  for (int64_t v194_i0 = 0; v194_i0 < 1; ++v194_i0) {
    for (int64_t v194_i1 = 0; v194_i1 < 64; ++v194_i1) {
      v194[v194_i1 + 64 * (v194_i0)] = v130[0 + v194_i1 * 1 + 64 * (0 + v194_i0 * 1)];
    }
  }
  std::vector<double> v195(std::begin(v194), std::end(v194));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v195;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (auto i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v195[i % v195.size()]);
  }
  auto pt = cc->MakeCKKSPackedPlaintext(pt_filled);
  v65[0] = pt;
  std::vector<float> v196(1 * 64);
  for (int64_t v196_i0 = 0; v196_i0 < 1; ++v196_i0) {
    for (int64_t v196_i1 = 0; v196_i1 < 64; ++v196_i1) {
      v196[v196_i1 + 64 * (v196_i0)] = v131[0 + v196_i1 * 1 + 64 * (0 + v196_i0 * 1)];
    }
  }
  std::vector<double> v197(std::begin(v196), std::end(v196));
  auto pt1_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt1_filled = v197;
  pt1_filled.clear();
  pt1_filled.reserve(pt1_filled_n);
  for (auto i = 0; i < pt1_filled_n; ++i) {
    pt1_filled.push_back(v197[i % v197.size()]);
  }
  auto pt1 = cc->MakeCKKSPackedPlaintext(pt1_filled);
  v65[1] = pt1;
  std::vector<float> v198(1 * 64);
  for (int64_t v198_i0 = 0; v198_i0 < 1; ++v198_i0) {
    for (int64_t v198_i1 = 0; v198_i1 < 64; ++v198_i1) {
      v198[v198_i1 + 64 * (v198_i0)] = v132[0 + v198_i1 * 1 + 64 * (0 + v198_i0 * 1)];
    }
  }
  std::vector<double> v199(std::begin(v198), std::end(v198));
  auto pt2_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt2_filled = v199;
  pt2_filled.clear();
  pt2_filled.reserve(pt2_filled_n);
  for (auto i = 0; i < pt2_filled_n; ++i) {
    pt2_filled.push_back(v199[i % v199.size()]);
  }
  auto pt2 = cc->MakeCKKSPackedPlaintext(pt2_filled);
  v65[2] = pt2;
  std::vector<float> v200(1 * 64);
  for (int64_t v200_i0 = 0; v200_i0 < 1; ++v200_i0) {
    for (int64_t v200_i1 = 0; v200_i1 < 64; ++v200_i1) {
      v200[v200_i1 + 64 * (v200_i0)] = v133[0 + v200_i1 * 1 + 64 * (0 + v200_i0 * 1)];
    }
  }
  std::vector<double> v201(std::begin(v200), std::end(v200));
  auto pt3_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt3_filled = v201;
  pt3_filled.clear();
  pt3_filled.reserve(pt3_filled_n);
  for (auto i = 0; i < pt3_filled_n; ++i) {
    pt3_filled.push_back(v201[i % v201.size()]);
  }
  auto pt3 = cc->MakeCKKSPackedPlaintext(pt3_filled);
  v65[3] = pt3;
  std::vector<float> v202(1 * 64);
  for (int64_t v202_i0 = 0; v202_i0 < 1; ++v202_i0) {
    for (int64_t v202_i1 = 0; v202_i1 < 64; ++v202_i1) {
      v202[v202_i1 + 64 * (v202_i0)] = v134[0 + v202_i1 * 1 + 64 * (0 + v202_i0 * 1)];
    }
  }
  std::vector<double> v203(std::begin(v202), std::end(v202));
  auto pt4_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt4_filled = v203;
  pt4_filled.clear();
  pt4_filled.reserve(pt4_filled_n);
  for (auto i = 0; i < pt4_filled_n; ++i) {
    pt4_filled.push_back(v203[i % v203.size()]);
  }
  auto pt4 = cc->MakeCKKSPackedPlaintext(pt4_filled);
  v65[4] = pt4;
  std::vector<float> v204(1 * 64);
  for (int64_t v204_i0 = 0; v204_i0 < 1; ++v204_i0) {
    for (int64_t v204_i1 = 0; v204_i1 < 64; ++v204_i1) {
      v204[v204_i1 + 64 * (v204_i0)] = v135[0 + v204_i1 * 1 + 64 * (0 + v204_i0 * 1)];
    }
  }
  std::vector<double> v205(std::begin(v204), std::end(v204));
  auto pt5_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt5_filled = v205;
  pt5_filled.clear();
  pt5_filled.reserve(pt5_filled_n);
  for (auto i = 0; i < pt5_filled_n; ++i) {
    pt5_filled.push_back(v205[i % v205.size()]);
  }
  auto pt5 = cc->MakeCKKSPackedPlaintext(pt5_filled);
  v65[5] = pt5;
  std::vector<float> v206(1 * 64);
  for (int64_t v206_i0 = 0; v206_i0 < 1; ++v206_i0) {
    for (int64_t v206_i1 = 0; v206_i1 < 64; ++v206_i1) {
      v206[v206_i1 + 64 * (v206_i0)] = v136[0 + v206_i1 * 1 + 64 * (0 + v206_i0 * 1)];
    }
  }
  std::vector<double> v207(std::begin(v206), std::end(v206));
  auto pt6_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt6_filled = v207;
  pt6_filled.clear();
  pt6_filled.reserve(pt6_filled_n);
  for (auto i = 0; i < pt6_filled_n; ++i) {
    pt6_filled.push_back(v207[i % v207.size()]);
  }
  auto pt6 = cc->MakeCKKSPackedPlaintext(pt6_filled);
  v65[6] = pt6;
  std::vector<float> v208(1 * 64);
  for (int64_t v208_i0 = 0; v208_i0 < 1; ++v208_i0) {
    for (int64_t v208_i1 = 0; v208_i1 < 64; ++v208_i1) {
      v208[v208_i1 + 64 * (v208_i0)] = v137[0 + v208_i1 * 1 + 64 * (0 + v208_i0 * 1)];
    }
  }
  std::vector<double> v209(std::begin(v208), std::end(v208));
  auto pt7_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt7_filled = v209;
  pt7_filled.clear();
  pt7_filled.reserve(pt7_filled_n);
  for (auto i = 0; i < pt7_filled_n; ++i) {
    pt7_filled.push_back(v209[i % v209.size()]);
  }
  auto pt7 = cc->MakeCKKSPackedPlaintext(pt7_filled);
  v65[7] = pt7;
  std::vector<float> v210(1 * 64);
  for (int64_t v210_i0 = 0; v210_i0 < 1; ++v210_i0) {
    for (int64_t v210_i1 = 0; v210_i1 < 64; ++v210_i1) {
      v210[v210_i1 + 64 * (v210_i0)] = v138[0 + v210_i1 * 1 + 64 * (0 + v210_i0 * 1)];
    }
  }
  std::vector<double> v211(std::begin(v210), std::end(v210));
  auto pt8_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt8_filled = v211;
  pt8_filled.clear();
  pt8_filled.reserve(pt8_filled_n);
  for (auto i = 0; i < pt8_filled_n; ++i) {
    pt8_filled.push_back(v211[i % v211.size()]);
  }
  auto pt8 = cc->MakeCKKSPackedPlaintext(pt8_filled);
  v65[8] = pt8;
  std::vector<float> v212(1 * 64);
  for (int64_t v212_i0 = 0; v212_i0 < 1; ++v212_i0) {
    for (int64_t v212_i1 = 0; v212_i1 < 64; ++v212_i1) {
      v212[v212_i1 + 64 * (v212_i0)] = v139[0 + v212_i1 * 1 + 64 * (0 + v212_i0 * 1)];
    }
  }
  std::vector<double> v213(std::begin(v212), std::end(v212));
  auto pt9_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt9_filled = v213;
  pt9_filled.clear();
  pt9_filled.reserve(pt9_filled_n);
  for (auto i = 0; i < pt9_filled_n; ++i) {
    pt9_filled.push_back(v213[i % v213.size()]);
  }
  auto pt9 = cc->MakeCKKSPackedPlaintext(pt9_filled);
  v65[9] = pt9;
  std::vector<float> v214(1 * 64);
  for (int64_t v214_i0 = 0; v214_i0 < 1; ++v214_i0) {
    for (int64_t v214_i1 = 0; v214_i1 < 64; ++v214_i1) {
      v214[v214_i1 + 64 * (v214_i0)] = v140[0 + v214_i1 * 1 + 64 * (0 + v214_i0 * 1)];
    }
  }
  std::vector<double> v215(std::begin(v214), std::end(v214));
  auto pt10_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt10_filled = v215;
  pt10_filled.clear();
  pt10_filled.reserve(pt10_filled_n);
  for (auto i = 0; i < pt10_filled_n; ++i) {
    pt10_filled.push_back(v215[i % v215.size()]);
  }
  auto pt10 = cc->MakeCKKSPackedPlaintext(pt10_filled);
  v65[10] = pt10;
  std::vector<float> v216(1 * 64);
  for (int64_t v216_i0 = 0; v216_i0 < 1; ++v216_i0) {
    for (int64_t v216_i1 = 0; v216_i1 < 64; ++v216_i1) {
      v216[v216_i1 + 64 * (v216_i0)] = v141[0 + v216_i1 * 1 + 64 * (0 + v216_i0 * 1)];
    }
  }
  std::vector<double> v217(std::begin(v216), std::end(v216));
  auto pt11_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt11_filled = v217;
  pt11_filled.clear();
  pt11_filled.reserve(pt11_filled_n);
  for (auto i = 0; i < pt11_filled_n; ++i) {
    pt11_filled.push_back(v217[i % v217.size()]);
  }
  auto pt11 = cc->MakeCKKSPackedPlaintext(pt11_filled);
  v65[11] = pt11;
  std::vector<float> v218(1 * 64);
  for (int64_t v218_i0 = 0; v218_i0 < 1; ++v218_i0) {
    for (int64_t v218_i1 = 0; v218_i1 < 64; ++v218_i1) {
      v218[v218_i1 + 64 * (v218_i0)] = v142[0 + v218_i1 * 1 + 64 * (0 + v218_i0 * 1)];
    }
  }
  std::vector<double> v219(std::begin(v218), std::end(v218));
  auto pt12_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt12_filled = v219;
  pt12_filled.clear();
  pt12_filled.reserve(pt12_filled_n);
  for (auto i = 0; i < pt12_filled_n; ++i) {
    pt12_filled.push_back(v219[i % v219.size()]);
  }
  auto pt12 = cc->MakeCKKSPackedPlaintext(pt12_filled);
  v65[12] = pt12;
  std::vector<float> v220(1 * 64);
  for (int64_t v220_i0 = 0; v220_i0 < 1; ++v220_i0) {
    for (int64_t v220_i1 = 0; v220_i1 < 64; ++v220_i1) {
      v220[v220_i1 + 64 * (v220_i0)] = v143[0 + v220_i1 * 1 + 64 * (0 + v220_i0 * 1)];
    }
  }
  std::vector<double> v221(std::begin(v220), std::end(v220));
  auto pt13_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt13_filled = v221;
  pt13_filled.clear();
  pt13_filled.reserve(pt13_filled_n);
  for (auto i = 0; i < pt13_filled_n; ++i) {
    pt13_filled.push_back(v221[i % v221.size()]);
  }
  auto pt13 = cc->MakeCKKSPackedPlaintext(pt13_filled);
  v65[13] = pt13;
  std::vector<float> v222(1 * 64);
  for (int64_t v222_i0 = 0; v222_i0 < 1; ++v222_i0) {
    for (int64_t v222_i1 = 0; v222_i1 < 64; ++v222_i1) {
      v222[v222_i1 + 64 * (v222_i0)] = v144[0 + v222_i1 * 1 + 64 * (0 + v222_i0 * 1)];
    }
  }
  std::vector<double> v223(std::begin(v222), std::end(v222));
  auto pt14_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt14_filled = v223;
  pt14_filled.clear();
  pt14_filled.reserve(pt14_filled_n);
  for (auto i = 0; i < pt14_filled_n; ++i) {
    pt14_filled.push_back(v223[i % v223.size()]);
  }
  auto pt14 = cc->MakeCKKSPackedPlaintext(pt14_filled);
  v65[14] = pt14;
  std::vector<float> v224(1 * 64);
  for (int64_t v224_i0 = 0; v224_i0 < 1; ++v224_i0) {
    for (int64_t v224_i1 = 0; v224_i1 < 64; ++v224_i1) {
      v224[v224_i1 + 64 * (v224_i0)] = v145[0 + v224_i1 * 1 + 64 * (0 + v224_i0 * 1)];
    }
  }
  std::vector<double> v225(std::begin(v224), std::end(v224));
  auto pt15_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt15_filled = v225;
  pt15_filled.clear();
  pt15_filled.reserve(pt15_filled_n);
  for (auto i = 0; i < pt15_filled_n; ++i) {
    pt15_filled.push_back(v225[i % v225.size()]);
  }
  auto pt15 = cc->MakeCKKSPackedPlaintext(pt15_filled);
  v65[15] = pt15;
  std::vector<float> v226(1 * 64);
  for (int64_t v226_i0 = 0; v226_i0 < 1; ++v226_i0) {
    for (int64_t v226_i1 = 0; v226_i1 < 64; ++v226_i1) {
      v226[v226_i1 + 64 * (v226_i0)] = v146[0 + v226_i1 * 1 + 64 * (0 + v226_i0 * 1)];
    }
  }
  std::vector<double> v227(std::begin(v226), std::end(v226));
  auto pt16_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt16_filled = v227;
  pt16_filled.clear();
  pt16_filled.reserve(pt16_filled_n);
  for (auto i = 0; i < pt16_filled_n; ++i) {
    pt16_filled.push_back(v227[i % v227.size()]);
  }
  auto pt16 = cc->MakeCKKSPackedPlaintext(pt16_filled);
  v65[16] = pt16;
  std::vector<float> v228(1 * 64);
  for (int64_t v228_i0 = 0; v228_i0 < 1; ++v228_i0) {
    for (int64_t v228_i1 = 0; v228_i1 < 64; ++v228_i1) {
      v228[v228_i1 + 64 * (v228_i0)] = v147[0 + v228_i1 * 1 + 64 * (0 + v228_i0 * 1)];
    }
  }
  std::vector<double> v229(std::begin(v228), std::end(v228));
  auto pt17_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt17_filled = v229;
  pt17_filled.clear();
  pt17_filled.reserve(pt17_filled_n);
  for (auto i = 0; i < pt17_filled_n; ++i) {
    pt17_filled.push_back(v229[i % v229.size()]);
  }
  auto pt17 = cc->MakeCKKSPackedPlaintext(pt17_filled);
  v65[17] = pt17;
  std::vector<float> v230(1 * 64);
  for (int64_t v230_i0 = 0; v230_i0 < 1; ++v230_i0) {
    for (int64_t v230_i1 = 0; v230_i1 < 64; ++v230_i1) {
      v230[v230_i1 + 64 * (v230_i0)] = v148[0 + v230_i1 * 1 + 64 * (0 + v230_i0 * 1)];
    }
  }
  std::vector<double> v231(std::begin(v230), std::end(v230));
  auto pt18_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt18_filled = v231;
  pt18_filled.clear();
  pt18_filled.reserve(pt18_filled_n);
  for (auto i = 0; i < pt18_filled_n; ++i) {
    pt18_filled.push_back(v231[i % v231.size()]);
  }
  auto pt18 = cc->MakeCKKSPackedPlaintext(pt18_filled);
  v65[18] = pt18;
  std::vector<float> v232(1 * 64);
  for (int64_t v232_i0 = 0; v232_i0 < 1; ++v232_i0) {
    for (int64_t v232_i1 = 0; v232_i1 < 64; ++v232_i1) {
      v232[v232_i1 + 64 * (v232_i0)] = v149[0 + v232_i1 * 1 + 64 * (0 + v232_i0 * 1)];
    }
  }
  std::vector<double> v233(std::begin(v232), std::end(v232));
  auto pt19_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt19_filled = v233;
  pt19_filled.clear();
  pt19_filled.reserve(pt19_filled_n);
  for (auto i = 0; i < pt19_filled_n; ++i) {
    pt19_filled.push_back(v233[i % v233.size()]);
  }
  auto pt19 = cc->MakeCKKSPackedPlaintext(pt19_filled);
  v65[19] = pt19;
  std::vector<float> v234(1 * 64);
  for (int64_t v234_i0 = 0; v234_i0 < 1; ++v234_i0) {
    for (int64_t v234_i1 = 0; v234_i1 < 64; ++v234_i1) {
      v234[v234_i1 + 64 * (v234_i0)] = v150[0 + v234_i1 * 1 + 64 * (0 + v234_i0 * 1)];
    }
  }
  std::vector<double> v235(std::begin(v234), std::end(v234));
  auto pt20_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt20_filled = v235;
  pt20_filled.clear();
  pt20_filled.reserve(pt20_filled_n);
  for (auto i = 0; i < pt20_filled_n; ++i) {
    pt20_filled.push_back(v235[i % v235.size()]);
  }
  auto pt20 = cc->MakeCKKSPackedPlaintext(pt20_filled);
  v65[20] = pt20;
  std::vector<float> v236(1 * 64);
  for (int64_t v236_i0 = 0; v236_i0 < 1; ++v236_i0) {
    for (int64_t v236_i1 = 0; v236_i1 < 64; ++v236_i1) {
      v236[v236_i1 + 64 * (v236_i0)] = v151[0 + v236_i1 * 1 + 64 * (0 + v236_i0 * 1)];
    }
  }
  std::vector<double> v237(std::begin(v236), std::end(v236));
  auto pt21_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt21_filled = v237;
  pt21_filled.clear();
  pt21_filled.reserve(pt21_filled_n);
  for (auto i = 0; i < pt21_filled_n; ++i) {
    pt21_filled.push_back(v237[i % v237.size()]);
  }
  auto pt21 = cc->MakeCKKSPackedPlaintext(pt21_filled);
  v65[21] = pt21;
  std::vector<float> v238(1 * 64);
  for (int64_t v238_i0 = 0; v238_i0 < 1; ++v238_i0) {
    for (int64_t v238_i1 = 0; v238_i1 < 64; ++v238_i1) {
      v238[v238_i1 + 64 * (v238_i0)] = v152[0 + v238_i1 * 1 + 64 * (0 + v238_i0 * 1)];
    }
  }
  std::vector<double> v239(std::begin(v238), std::end(v238));
  auto pt22_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt22_filled = v239;
  pt22_filled.clear();
  pt22_filled.reserve(pt22_filled_n);
  for (auto i = 0; i < pt22_filled_n; ++i) {
    pt22_filled.push_back(v239[i % v239.size()]);
  }
  auto pt22 = cc->MakeCKKSPackedPlaintext(pt22_filled);
  v65[22] = pt22;
  std::vector<float> v240(1 * 64);
  for (int64_t v240_i0 = 0; v240_i0 < 1; ++v240_i0) {
    for (int64_t v240_i1 = 0; v240_i1 < 64; ++v240_i1) {
      v240[v240_i1 + 64 * (v240_i0)] = v153[0 + v240_i1 * 1 + 64 * (0 + v240_i0 * 1)];
    }
  }
  std::vector<double> v241(std::begin(v240), std::end(v240));
  auto pt23_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt23_filled = v241;
  pt23_filled.clear();
  pt23_filled.reserve(pt23_filled_n);
  for (auto i = 0; i < pt23_filled_n; ++i) {
    pt23_filled.push_back(v241[i % v241.size()]);
  }
  auto pt23 = cc->MakeCKKSPackedPlaintext(pt23_filled);
  v65[23] = pt23;
  std::vector<float> v242(1 * 64);
  for (int64_t v242_i0 = 0; v242_i0 < 1; ++v242_i0) {
    for (int64_t v242_i1 = 0; v242_i1 < 64; ++v242_i1) {
      v242[v242_i1 + 64 * (v242_i0)] = v154[0 + v242_i1 * 1 + 64 * (0 + v242_i0 * 1)];
    }
  }
  std::vector<double> v243(std::begin(v242), std::end(v242));
  auto pt24_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt24_filled = v243;
  pt24_filled.clear();
  pt24_filled.reserve(pt24_filled_n);
  for (auto i = 0; i < pt24_filled_n; ++i) {
    pt24_filled.push_back(v243[i % v243.size()]);
  }
  auto pt24 = cc->MakeCKKSPackedPlaintext(pt24_filled);
  v65[24] = pt24;
  std::vector<float> v244(1 * 64);
  for (int64_t v244_i0 = 0; v244_i0 < 1; ++v244_i0) {
    for (int64_t v244_i1 = 0; v244_i1 < 64; ++v244_i1) {
      v244[v244_i1 + 64 * (v244_i0)] = v155[0 + v244_i1 * 1 + 64 * (0 + v244_i0 * 1)];
    }
  }
  std::vector<double> v245(std::begin(v244), std::end(v244));
  auto pt25_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt25_filled = v245;
  pt25_filled.clear();
  pt25_filled.reserve(pt25_filled_n);
  for (auto i = 0; i < pt25_filled_n; ++i) {
    pt25_filled.push_back(v245[i % v245.size()]);
  }
  auto pt25 = cc->MakeCKKSPackedPlaintext(pt25_filled);
  v65[25] = pt25;
  std::vector<float> v246(1 * 64);
  for (int64_t v246_i0 = 0; v246_i0 < 1; ++v246_i0) {
    for (int64_t v246_i1 = 0; v246_i1 < 64; ++v246_i1) {
      v246[v246_i1 + 64 * (v246_i0)] = v156[0 + v246_i1 * 1 + 64 * (0 + v246_i0 * 1)];
    }
  }
  std::vector<double> v247(std::begin(v246), std::end(v246));
  auto pt26_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt26_filled = v247;
  pt26_filled.clear();
  pt26_filled.reserve(pt26_filled_n);
  for (auto i = 0; i < pt26_filled_n; ++i) {
    pt26_filled.push_back(v247[i % v247.size()]);
  }
  auto pt26 = cc->MakeCKKSPackedPlaintext(pt26_filled);
  v65[26] = pt26;
  std::vector<float> v248(1 * 64);
  for (int64_t v248_i0 = 0; v248_i0 < 1; ++v248_i0) {
    for (int64_t v248_i1 = 0; v248_i1 < 64; ++v248_i1) {
      v248[v248_i1 + 64 * (v248_i0)] = v157[0 + v248_i1 * 1 + 64 * (0 + v248_i0 * 1)];
    }
  }
  std::vector<double> v249(std::begin(v248), std::end(v248));
  auto pt27_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt27_filled = v249;
  pt27_filled.clear();
  pt27_filled.reserve(pt27_filled_n);
  for (auto i = 0; i < pt27_filled_n; ++i) {
    pt27_filled.push_back(v249[i % v249.size()]);
  }
  auto pt27 = cc->MakeCKKSPackedPlaintext(pt27_filled);
  v65[27] = pt27;
  std::vector<float> v250(1 * 64);
  for (int64_t v250_i0 = 0; v250_i0 < 1; ++v250_i0) {
    for (int64_t v250_i1 = 0; v250_i1 < 64; ++v250_i1) {
      v250[v250_i1 + 64 * (v250_i0)] = v158[0 + v250_i1 * 1 + 64 * (0 + v250_i0 * 1)];
    }
  }
  std::vector<double> v251(std::begin(v250), std::end(v250));
  auto pt28_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt28_filled = v251;
  pt28_filled.clear();
  pt28_filled.reserve(pt28_filled_n);
  for (auto i = 0; i < pt28_filled_n; ++i) {
    pt28_filled.push_back(v251[i % v251.size()]);
  }
  auto pt28 = cc->MakeCKKSPackedPlaintext(pt28_filled);
  v65[28] = pt28;
  std::vector<float> v252(1 * 64);
  for (int64_t v252_i0 = 0; v252_i0 < 1; ++v252_i0) {
    for (int64_t v252_i1 = 0; v252_i1 < 64; ++v252_i1) {
      v252[v252_i1 + 64 * (v252_i0)] = v159[0 + v252_i1 * 1 + 64 * (0 + v252_i0 * 1)];
    }
  }
  std::vector<double> v253(std::begin(v252), std::end(v252));
  auto pt29_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt29_filled = v253;
  pt29_filled.clear();
  pt29_filled.reserve(pt29_filled_n);
  for (auto i = 0; i < pt29_filled_n; ++i) {
    pt29_filled.push_back(v253[i % v253.size()]);
  }
  auto pt29 = cc->MakeCKKSPackedPlaintext(pt29_filled);
  v65[29] = pt29;
  std::vector<float> v254(1 * 64);
  for (int64_t v254_i0 = 0; v254_i0 < 1; ++v254_i0) {
    for (int64_t v254_i1 = 0; v254_i1 < 64; ++v254_i1) {
      v254[v254_i1 + 64 * (v254_i0)] = v160[0 + v254_i1 * 1 + 64 * (0 + v254_i0 * 1)];
    }
  }
  std::vector<double> v255(std::begin(v254), std::end(v254));
  auto pt30_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt30_filled = v255;
  pt30_filled.clear();
  pt30_filled.reserve(pt30_filled_n);
  for (auto i = 0; i < pt30_filled_n; ++i) {
    pt30_filled.push_back(v255[i % v255.size()]);
  }
  auto pt30 = cc->MakeCKKSPackedPlaintext(pt30_filled);
  v65[30] = pt30;
  std::vector<float> v256(1 * 64);
  for (int64_t v256_i0 = 0; v256_i0 < 1; ++v256_i0) {
    for (int64_t v256_i1 = 0; v256_i1 < 64; ++v256_i1) {
      v256[v256_i1 + 64 * (v256_i0)] = v161[0 + v256_i1 * 1 + 64 * (0 + v256_i0 * 1)];
    }
  }
  std::vector<double> v257(std::begin(v256), std::end(v256));
  auto pt31_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt31_filled = v257;
  pt31_filled.clear();
  pt31_filled.reserve(pt31_filled_n);
  for (auto i = 0; i < pt31_filled_n; ++i) {
    pt31_filled.push_back(v257[i % v257.size()]);
  }
  auto pt31 = cc->MakeCKKSPackedPlaintext(pt31_filled);
  v65[31] = pt31;
  std::vector<float> v258(1 * 64);
  for (int64_t v258_i0 = 0; v258_i0 < 1; ++v258_i0) {
    for (int64_t v258_i1 = 0; v258_i1 < 64; ++v258_i1) {
      v258[v258_i1 + 64 * (v258_i0)] = v162[0 + v258_i1 * 1 + 64 * (0 + v258_i0 * 1)];
    }
  }
  std::vector<double> v259(std::begin(v258), std::end(v258));
  auto pt32_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt32_filled = v259;
  pt32_filled.clear();
  pt32_filled.reserve(pt32_filled_n);
  for (auto i = 0; i < pt32_filled_n; ++i) {
    pt32_filled.push_back(v259[i % v259.size()]);
  }
  auto pt32 = cc->MakeCKKSPackedPlaintext(pt32_filled);
  v65[32] = pt32;
  std::vector<float> v260(1 * 64);
  for (int64_t v260_i0 = 0; v260_i0 < 1; ++v260_i0) {
    for (int64_t v260_i1 = 0; v260_i1 < 64; ++v260_i1) {
      v260[v260_i1 + 64 * (v260_i0)] = v163[0 + v260_i1 * 1 + 64 * (0 + v260_i0 * 1)];
    }
  }
  std::vector<double> v261(std::begin(v260), std::end(v260));
  auto pt33_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt33_filled = v261;
  pt33_filled.clear();
  pt33_filled.reserve(pt33_filled_n);
  for (auto i = 0; i < pt33_filled_n; ++i) {
    pt33_filled.push_back(v261[i % v261.size()]);
  }
  auto pt33 = cc->MakeCKKSPackedPlaintext(pt33_filled);
  v65[33] = pt33;
  std::vector<float> v262(1 * 64);
  for (int64_t v262_i0 = 0; v262_i0 < 1; ++v262_i0) {
    for (int64_t v262_i1 = 0; v262_i1 < 64; ++v262_i1) {
      v262[v262_i1 + 64 * (v262_i0)] = v164[0 + v262_i1 * 1 + 64 * (0 + v262_i0 * 1)];
    }
  }
  std::vector<double> v263(std::begin(v262), std::end(v262));
  auto pt34_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt34_filled = v263;
  pt34_filled.clear();
  pt34_filled.reserve(pt34_filled_n);
  for (auto i = 0; i < pt34_filled_n; ++i) {
    pt34_filled.push_back(v263[i % v263.size()]);
  }
  auto pt34 = cc->MakeCKKSPackedPlaintext(pt34_filled);
  v65[34] = pt34;
  std::vector<float> v264(1 * 64);
  for (int64_t v264_i0 = 0; v264_i0 < 1; ++v264_i0) {
    for (int64_t v264_i1 = 0; v264_i1 < 64; ++v264_i1) {
      v264[v264_i1 + 64 * (v264_i0)] = v165[0 + v264_i1 * 1 + 64 * (0 + v264_i0 * 1)];
    }
  }
  std::vector<double> v265(std::begin(v264), std::end(v264));
  auto pt35_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt35_filled = v265;
  pt35_filled.clear();
  pt35_filled.reserve(pt35_filled_n);
  for (auto i = 0; i < pt35_filled_n; ++i) {
    pt35_filled.push_back(v265[i % v265.size()]);
  }
  auto pt35 = cc->MakeCKKSPackedPlaintext(pt35_filled);
  v65[35] = pt35;
  std::vector<float> v266(1 * 64);
  for (int64_t v266_i0 = 0; v266_i0 < 1; ++v266_i0) {
    for (int64_t v266_i1 = 0; v266_i1 < 64; ++v266_i1) {
      v266[v266_i1 + 64 * (v266_i0)] = v166[0 + v266_i1 * 1 + 64 * (0 + v266_i0 * 1)];
    }
  }
  std::vector<double> v267(std::begin(v266), std::end(v266));
  auto pt36_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt36_filled = v267;
  pt36_filled.clear();
  pt36_filled.reserve(pt36_filled_n);
  for (auto i = 0; i < pt36_filled_n; ++i) {
    pt36_filled.push_back(v267[i % v267.size()]);
  }
  auto pt36 = cc->MakeCKKSPackedPlaintext(pt36_filled);
  v65[36] = pt36;
  std::vector<float> v268(1 * 64);
  for (int64_t v268_i0 = 0; v268_i0 < 1; ++v268_i0) {
    for (int64_t v268_i1 = 0; v268_i1 < 64; ++v268_i1) {
      v268[v268_i1 + 64 * (v268_i0)] = v167[0 + v268_i1 * 1 + 64 * (0 + v268_i0 * 1)];
    }
  }
  std::vector<double> v269(std::begin(v268), std::end(v268));
  auto pt37_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt37_filled = v269;
  pt37_filled.clear();
  pt37_filled.reserve(pt37_filled_n);
  for (auto i = 0; i < pt37_filled_n; ++i) {
    pt37_filled.push_back(v269[i % v269.size()]);
  }
  auto pt37 = cc->MakeCKKSPackedPlaintext(pt37_filled);
  v65[37] = pt37;
  std::vector<float> v270(1 * 64);
  for (int64_t v270_i0 = 0; v270_i0 < 1; ++v270_i0) {
    for (int64_t v270_i1 = 0; v270_i1 < 64; ++v270_i1) {
      v270[v270_i1 + 64 * (v270_i0)] = v168[0 + v270_i1 * 1 + 64 * (0 + v270_i0 * 1)];
    }
  }
  std::vector<double> v271(std::begin(v270), std::end(v270));
  auto pt38_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt38_filled = v271;
  pt38_filled.clear();
  pt38_filled.reserve(pt38_filled_n);
  for (auto i = 0; i < pt38_filled_n; ++i) {
    pt38_filled.push_back(v271[i % v271.size()]);
  }
  auto pt38 = cc->MakeCKKSPackedPlaintext(pt38_filled);
  v65[38] = pt38;
  std::vector<float> v272(1 * 64);
  for (int64_t v272_i0 = 0; v272_i0 < 1; ++v272_i0) {
    for (int64_t v272_i1 = 0; v272_i1 < 64; ++v272_i1) {
      v272[v272_i1 + 64 * (v272_i0)] = v169[0 + v272_i1 * 1 + 64 * (0 + v272_i0 * 1)];
    }
  }
  std::vector<double> v273(std::begin(v272), std::end(v272));
  auto pt39_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt39_filled = v273;
  pt39_filled.clear();
  pt39_filled.reserve(pt39_filled_n);
  for (auto i = 0; i < pt39_filled_n; ++i) {
    pt39_filled.push_back(v273[i % v273.size()]);
  }
  auto pt39 = cc->MakeCKKSPackedPlaintext(pt39_filled);
  v65[39] = pt39;
  std::vector<float> v274(1 * 64);
  for (int64_t v274_i0 = 0; v274_i0 < 1; ++v274_i0) {
    for (int64_t v274_i1 = 0; v274_i1 < 64; ++v274_i1) {
      v274[v274_i1 + 64 * (v274_i0)] = v170[0 + v274_i1 * 1 + 64 * (0 + v274_i0 * 1)];
    }
  }
  std::vector<double> v275(std::begin(v274), std::end(v274));
  auto pt40_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt40_filled = v275;
  pt40_filled.clear();
  pt40_filled.reserve(pt40_filled_n);
  for (auto i = 0; i < pt40_filled_n; ++i) {
    pt40_filled.push_back(v275[i % v275.size()]);
  }
  auto pt40 = cc->MakeCKKSPackedPlaintext(pt40_filled);
  v65[40] = pt40;
  std::vector<float> v276(1 * 64);
  for (int64_t v276_i0 = 0; v276_i0 < 1; ++v276_i0) {
    for (int64_t v276_i1 = 0; v276_i1 < 64; ++v276_i1) {
      v276[v276_i1 + 64 * (v276_i0)] = v171[0 + v276_i1 * 1 + 64 * (0 + v276_i0 * 1)];
    }
  }
  std::vector<double> v277(std::begin(v276), std::end(v276));
  auto pt41_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt41_filled = v277;
  pt41_filled.clear();
  pt41_filled.reserve(pt41_filled_n);
  for (auto i = 0; i < pt41_filled_n; ++i) {
    pt41_filled.push_back(v277[i % v277.size()]);
  }
  auto pt41 = cc->MakeCKKSPackedPlaintext(pt41_filled);
  v65[41] = pt41;
  std::vector<float> v278(1 * 64);
  for (int64_t v278_i0 = 0; v278_i0 < 1; ++v278_i0) {
    for (int64_t v278_i1 = 0; v278_i1 < 64; ++v278_i1) {
      v278[v278_i1 + 64 * (v278_i0)] = v172[0 + v278_i1 * 1 + 64 * (0 + v278_i0 * 1)];
    }
  }
  std::vector<double> v279(std::begin(v278), std::end(v278));
  auto pt42_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt42_filled = v279;
  pt42_filled.clear();
  pt42_filled.reserve(pt42_filled_n);
  for (auto i = 0; i < pt42_filled_n; ++i) {
    pt42_filled.push_back(v279[i % v279.size()]);
  }
  auto pt42 = cc->MakeCKKSPackedPlaintext(pt42_filled);
  v65[42] = pt42;
  std::vector<float> v280(1 * 64);
  for (int64_t v280_i0 = 0; v280_i0 < 1; ++v280_i0) {
    for (int64_t v280_i1 = 0; v280_i1 < 64; ++v280_i1) {
      v280[v280_i1 + 64 * (v280_i0)] = v173[0 + v280_i1 * 1 + 64 * (0 + v280_i0 * 1)];
    }
  }
  std::vector<double> v281(std::begin(v280), std::end(v280));
  auto pt43_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt43_filled = v281;
  pt43_filled.clear();
  pt43_filled.reserve(pt43_filled_n);
  for (auto i = 0; i < pt43_filled_n; ++i) {
    pt43_filled.push_back(v281[i % v281.size()]);
  }
  auto pt43 = cc->MakeCKKSPackedPlaintext(pt43_filled);
  v65[43] = pt43;
  std::vector<float> v282(1 * 64);
  for (int64_t v282_i0 = 0; v282_i0 < 1; ++v282_i0) {
    for (int64_t v282_i1 = 0; v282_i1 < 64; ++v282_i1) {
      v282[v282_i1 + 64 * (v282_i0)] = v174[0 + v282_i1 * 1 + 64 * (0 + v282_i0 * 1)];
    }
  }
  std::vector<double> v283(std::begin(v282), std::end(v282));
  auto pt44_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt44_filled = v283;
  pt44_filled.clear();
  pt44_filled.reserve(pt44_filled_n);
  for (auto i = 0; i < pt44_filled_n; ++i) {
    pt44_filled.push_back(v283[i % v283.size()]);
  }
  auto pt44 = cc->MakeCKKSPackedPlaintext(pt44_filled);
  v65[44] = pt44;
  std::vector<float> v284(1 * 64);
  for (int64_t v284_i0 = 0; v284_i0 < 1; ++v284_i0) {
    for (int64_t v284_i1 = 0; v284_i1 < 64; ++v284_i1) {
      v284[v284_i1 + 64 * (v284_i0)] = v175[0 + v284_i1 * 1 + 64 * (0 + v284_i0 * 1)];
    }
  }
  std::vector<double> v285(std::begin(v284), std::end(v284));
  auto pt45_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt45_filled = v285;
  pt45_filled.clear();
  pt45_filled.reserve(pt45_filled_n);
  for (auto i = 0; i < pt45_filled_n; ++i) {
    pt45_filled.push_back(v285[i % v285.size()]);
  }
  auto pt45 = cc->MakeCKKSPackedPlaintext(pt45_filled);
  v65[45] = pt45;
  std::vector<float> v286(1 * 64);
  for (int64_t v286_i0 = 0; v286_i0 < 1; ++v286_i0) {
    for (int64_t v286_i1 = 0; v286_i1 < 64; ++v286_i1) {
      v286[v286_i1 + 64 * (v286_i0)] = v176[0 + v286_i1 * 1 + 64 * (0 + v286_i0 * 1)];
    }
  }
  std::vector<double> v287(std::begin(v286), std::end(v286));
  auto pt46_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt46_filled = v287;
  pt46_filled.clear();
  pt46_filled.reserve(pt46_filled_n);
  for (auto i = 0; i < pt46_filled_n; ++i) {
    pt46_filled.push_back(v287[i % v287.size()]);
  }
  auto pt46 = cc->MakeCKKSPackedPlaintext(pt46_filled);
  v65[46] = pt46;
  std::vector<float> v288(1 * 64);
  for (int64_t v288_i0 = 0; v288_i0 < 1; ++v288_i0) {
    for (int64_t v288_i1 = 0; v288_i1 < 64; ++v288_i1) {
      v288[v288_i1 + 64 * (v288_i0)] = v177[0 + v288_i1 * 1 + 64 * (0 + v288_i0 * 1)];
    }
  }
  std::vector<double> v289(std::begin(v288), std::end(v288));
  auto pt47_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt47_filled = v289;
  pt47_filled.clear();
  pt47_filled.reserve(pt47_filled_n);
  for (auto i = 0; i < pt47_filled_n; ++i) {
    pt47_filled.push_back(v289[i % v289.size()]);
  }
  auto pt47 = cc->MakeCKKSPackedPlaintext(pt47_filled);
  v65[47] = pt47;
  std::vector<float> v290(1 * 64);
  for (int64_t v290_i0 = 0; v290_i0 < 1; ++v290_i0) {
    for (int64_t v290_i1 = 0; v290_i1 < 64; ++v290_i1) {
      v290[v290_i1 + 64 * (v290_i0)] = v178[0 + v290_i1 * 1 + 64 * (0 + v290_i0 * 1)];
    }
  }
  std::vector<double> v291(std::begin(v290), std::end(v290));
  auto pt48_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt48_filled = v291;
  pt48_filled.clear();
  pt48_filled.reserve(pt48_filled_n);
  for (auto i = 0; i < pt48_filled_n; ++i) {
    pt48_filled.push_back(v291[i % v291.size()]);
  }
  auto pt48 = cc->MakeCKKSPackedPlaintext(pt48_filled);
  v65[48] = pt48;
  std::vector<float> v292(1 * 64);
  for (int64_t v292_i0 = 0; v292_i0 < 1; ++v292_i0) {
    for (int64_t v292_i1 = 0; v292_i1 < 64; ++v292_i1) {
      v292[v292_i1 + 64 * (v292_i0)] = v179[0 + v292_i1 * 1 + 64 * (0 + v292_i0 * 1)];
    }
  }
  std::vector<double> v293(std::begin(v292), std::end(v292));
  auto pt49_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt49_filled = v293;
  pt49_filled.clear();
  pt49_filled.reserve(pt49_filled_n);
  for (auto i = 0; i < pt49_filled_n; ++i) {
    pt49_filled.push_back(v293[i % v293.size()]);
  }
  auto pt49 = cc->MakeCKKSPackedPlaintext(pt49_filled);
  v65[49] = pt49;
  std::vector<float> v294(1 * 64);
  for (int64_t v294_i0 = 0; v294_i0 < 1; ++v294_i0) {
    for (int64_t v294_i1 = 0; v294_i1 < 64; ++v294_i1) {
      v294[v294_i1 + 64 * (v294_i0)] = v180[0 + v294_i1 * 1 + 64 * (0 + v294_i0 * 1)];
    }
  }
  std::vector<double> v295(std::begin(v294), std::end(v294));
  auto pt50_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt50_filled = v295;
  pt50_filled.clear();
  pt50_filled.reserve(pt50_filled_n);
  for (auto i = 0; i < pt50_filled_n; ++i) {
    pt50_filled.push_back(v295[i % v295.size()]);
  }
  auto pt50 = cc->MakeCKKSPackedPlaintext(pt50_filled);
  v65[50] = pt50;
  std::vector<float> v296(1 * 64);
  for (int64_t v296_i0 = 0; v296_i0 < 1; ++v296_i0) {
    for (int64_t v296_i1 = 0; v296_i1 < 64; ++v296_i1) {
      v296[v296_i1 + 64 * (v296_i0)] = v181[0 + v296_i1 * 1 + 64 * (0 + v296_i0 * 1)];
    }
  }
  std::vector<double> v297(std::begin(v296), std::end(v296));
  auto pt51_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt51_filled = v297;
  pt51_filled.clear();
  pt51_filled.reserve(pt51_filled_n);
  for (auto i = 0; i < pt51_filled_n; ++i) {
    pt51_filled.push_back(v297[i % v297.size()]);
  }
  auto pt51 = cc->MakeCKKSPackedPlaintext(pt51_filled);
  v65[51] = pt51;
  std::vector<float> v298(1 * 64);
  for (int64_t v298_i0 = 0; v298_i0 < 1; ++v298_i0) {
    for (int64_t v298_i1 = 0; v298_i1 < 64; ++v298_i1) {
      v298[v298_i1 + 64 * (v298_i0)] = v182[0 + v298_i1 * 1 + 64 * (0 + v298_i0 * 1)];
    }
  }
  std::vector<double> v299(std::begin(v298), std::end(v298));
  auto pt52_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt52_filled = v299;
  pt52_filled.clear();
  pt52_filled.reserve(pt52_filled_n);
  for (auto i = 0; i < pt52_filled_n; ++i) {
    pt52_filled.push_back(v299[i % v299.size()]);
  }
  auto pt52 = cc->MakeCKKSPackedPlaintext(pt52_filled);
  v65[52] = pt52;
  std::vector<float> v300(1 * 64);
  for (int64_t v300_i0 = 0; v300_i0 < 1; ++v300_i0) {
    for (int64_t v300_i1 = 0; v300_i1 < 64; ++v300_i1) {
      v300[v300_i1 + 64 * (v300_i0)] = v183[0 + v300_i1 * 1 + 64 * (0 + v300_i0 * 1)];
    }
  }
  std::vector<double> v301(std::begin(v300), std::end(v300));
  auto pt53_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt53_filled = v301;
  pt53_filled.clear();
  pt53_filled.reserve(pt53_filled_n);
  for (auto i = 0; i < pt53_filled_n; ++i) {
    pt53_filled.push_back(v301[i % v301.size()]);
  }
  auto pt53 = cc->MakeCKKSPackedPlaintext(pt53_filled);
  v65[53] = pt53;
  std::vector<float> v302(1 * 64);
  for (int64_t v302_i0 = 0; v302_i0 < 1; ++v302_i0) {
    for (int64_t v302_i1 = 0; v302_i1 < 64; ++v302_i1) {
      v302[v302_i1 + 64 * (v302_i0)] = v184[0 + v302_i1 * 1 + 64 * (0 + v302_i0 * 1)];
    }
  }
  std::vector<double> v303(std::begin(v302), std::end(v302));
  auto pt54_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt54_filled = v303;
  pt54_filled.clear();
  pt54_filled.reserve(pt54_filled_n);
  for (auto i = 0; i < pt54_filled_n; ++i) {
    pt54_filled.push_back(v303[i % v303.size()]);
  }
  auto pt54 = cc->MakeCKKSPackedPlaintext(pt54_filled);
  v65[54] = pt54;
  std::vector<float> v304(1 * 64);
  for (int64_t v304_i0 = 0; v304_i0 < 1; ++v304_i0) {
    for (int64_t v304_i1 = 0; v304_i1 < 64; ++v304_i1) {
      v304[v304_i1 + 64 * (v304_i0)] = v185[0 + v304_i1 * 1 + 64 * (0 + v304_i0 * 1)];
    }
  }
  std::vector<double> v305(std::begin(v304), std::end(v304));
  auto pt55_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt55_filled = v305;
  pt55_filled.clear();
  pt55_filled.reserve(pt55_filled_n);
  for (auto i = 0; i < pt55_filled_n; ++i) {
    pt55_filled.push_back(v305[i % v305.size()]);
  }
  auto pt55 = cc->MakeCKKSPackedPlaintext(pt55_filled);
  v65[55] = pt55;
  std::vector<float> v306(1 * 64);
  for (int64_t v306_i0 = 0; v306_i0 < 1; ++v306_i0) {
    for (int64_t v306_i1 = 0; v306_i1 < 64; ++v306_i1) {
      v306[v306_i1 + 64 * (v306_i0)] = v186[0 + v306_i1 * 1 + 64 * (0 + v306_i0 * 1)];
    }
  }
  std::vector<double> v307(std::begin(v306), std::end(v306));
  auto pt56_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt56_filled = v307;
  pt56_filled.clear();
  pt56_filled.reserve(pt56_filled_n);
  for (auto i = 0; i < pt56_filled_n; ++i) {
    pt56_filled.push_back(v307[i % v307.size()]);
  }
  auto pt56 = cc->MakeCKKSPackedPlaintext(pt56_filled);
  v65[56] = pt56;
  std::vector<float> v308(1 * 64);
  for (int64_t v308_i0 = 0; v308_i0 < 1; ++v308_i0) {
    for (int64_t v308_i1 = 0; v308_i1 < 64; ++v308_i1) {
      v308[v308_i1 + 64 * (v308_i0)] = v187[0 + v308_i1 * 1 + 64 * (0 + v308_i0 * 1)];
    }
  }
  std::vector<double> v309(std::begin(v308), std::end(v308));
  auto pt57_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt57_filled = v309;
  pt57_filled.clear();
  pt57_filled.reserve(pt57_filled_n);
  for (auto i = 0; i < pt57_filled_n; ++i) {
    pt57_filled.push_back(v309[i % v309.size()]);
  }
  auto pt57 = cc->MakeCKKSPackedPlaintext(pt57_filled);
  v65[57] = pt57;
  std::vector<float> v310(1 * 64);
  for (int64_t v310_i0 = 0; v310_i0 < 1; ++v310_i0) {
    for (int64_t v310_i1 = 0; v310_i1 < 64; ++v310_i1) {
      v310[v310_i1 + 64 * (v310_i0)] = v188[0 + v310_i1 * 1 + 64 * (0 + v310_i0 * 1)];
    }
  }
  std::vector<double> v311(std::begin(v310), std::end(v310));
  auto pt58_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt58_filled = v311;
  pt58_filled.clear();
  pt58_filled.reserve(pt58_filled_n);
  for (auto i = 0; i < pt58_filled_n; ++i) {
    pt58_filled.push_back(v311[i % v311.size()]);
  }
  auto pt58 = cc->MakeCKKSPackedPlaintext(pt58_filled);
  v65[58] = pt58;
  std::vector<float> v312(1 * 64);
  for (int64_t v312_i0 = 0; v312_i0 < 1; ++v312_i0) {
    for (int64_t v312_i1 = 0; v312_i1 < 64; ++v312_i1) {
      v312[v312_i1 + 64 * (v312_i0)] = v189[0 + v312_i1 * 1 + 64 * (0 + v312_i0 * 1)];
    }
  }
  std::vector<double> v313(std::begin(v312), std::end(v312));
  auto pt59_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt59_filled = v313;
  pt59_filled.clear();
  pt59_filled.reserve(pt59_filled_n);
  for (auto i = 0; i < pt59_filled_n; ++i) {
    pt59_filled.push_back(v313[i % v313.size()]);
  }
  auto pt59 = cc->MakeCKKSPackedPlaintext(pt59_filled);
  v65[59] = pt59;
  std::vector<float> v314(1 * 64);
  for (int64_t v314_i0 = 0; v314_i0 < 1; ++v314_i0) {
    for (int64_t v314_i1 = 0; v314_i1 < 64; ++v314_i1) {
      v314[v314_i1 + 64 * (v314_i0)] = v190[0 + v314_i1 * 1 + 64 * (0 + v314_i0 * 1)];
    }
  }
  std::vector<double> v315(std::begin(v314), std::end(v314));
  auto pt60_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt60_filled = v315;
  pt60_filled.clear();
  pt60_filled.reserve(pt60_filled_n);
  for (auto i = 0; i < pt60_filled_n; ++i) {
    pt60_filled.push_back(v315[i % v315.size()]);
  }
  auto pt60 = cc->MakeCKKSPackedPlaintext(pt60_filled);
  v65[60] = pt60;
  std::vector<float> v316(1 * 64);
  for (int64_t v316_i0 = 0; v316_i0 < 1; ++v316_i0) {
    for (int64_t v316_i1 = 0; v316_i1 < 64; ++v316_i1) {
      v316[v316_i1 + 64 * (v316_i0)] = v191[0 + v316_i1 * 1 + 64 * (0 + v316_i0 * 1)];
    }
  }
  std::vector<double> v317(std::begin(v316), std::end(v316));
  auto pt61_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt61_filled = v317;
  pt61_filled.clear();
  pt61_filled.reserve(pt61_filled_n);
  for (auto i = 0; i < pt61_filled_n; ++i) {
    pt61_filled.push_back(v317[i % v317.size()]);
  }
  auto pt61 = cc->MakeCKKSPackedPlaintext(pt61_filled);
  v65[61] = pt61;
  std::vector<float> v318(1 * 64);
  for (int64_t v318_i0 = 0; v318_i0 < 1; ++v318_i0) {
    for (int64_t v318_i1 = 0; v318_i1 < 64; ++v318_i1) {
      v318[v318_i1 + 64 * (v318_i0)] = v192[0 + v318_i1 * 1 + 64 * (0 + v318_i0 * 1)];
    }
  }
  std::vector<double> v319(std::begin(v318), std::end(v318));
  auto pt62_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt62_filled = v319;
  pt62_filled.clear();
  pt62_filled.reserve(pt62_filled_n);
  for (auto i = 0; i < pt62_filled_n; ++i) {
    pt62_filled.push_back(v319[i % v319.size()]);
  }
  auto pt62 = cc->MakeCKKSPackedPlaintext(pt62_filled);
  v65[62] = pt62;
  std::vector<float> v320(1 * 64);
  for (int64_t v320_i0 = 0; v320_i0 < 1; ++v320_i0) {
    for (int64_t v320_i1 = 0; v320_i1 < 64; ++v320_i1) {
      v320[v320_i1 + 64 * (v320_i0)] = v193[0 + v320_i1 * 1 + 64 * (0 + v320_i0 * 1)];
    }
  }
  std::vector<double> v321(std::begin(v320), std::end(v320));
  auto pt63_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt63_filled = v321;
  pt63_filled.clear();
  pt63_filled.reserve(pt63_filled_n);
  for (auto i = 0; i < pt63_filled_n; ++i) {
    pt63_filled.push_back(v321[i % v321.size()]);
  }
  auto pt63 = cc->MakeCKKSPackedPlaintext(pt63_filled);
  v65[63] = pt63;
  return v65;
}
std::vector<CiphertextT> matvec_roll__preprocessed(CryptoContextT cc, std::vector<CiphertextT> v0, std::vector<float> v1, const std::vector<Plaintext>& v2) {
  std::vector<size_t> v3 = {5, 4, 7, 6, 3, 1, 2};
  [[maybe_unused]] size_t v4 = 0;
  [[maybe_unused]] size_t v5 = 1;
  [[maybe_unused]] size_t v6 = 2;
  [[maybe_unused]] size_t v7 = 3;
  [[maybe_unused]] size_t v8 = 4;
  [[maybe_unused]] size_t v9 = 5;
  [[maybe_unused]] size_t v10 = 6;
  [[maybe_unused]] size_t v11 = 7;
  [[maybe_unused]] size_t v12 = 8;
  [[maybe_unused]] size_t v13 = 16;
  [[maybe_unused]] size_t v14 = 24;
  [[maybe_unused]] size_t v15 = 32;
  [[maybe_unused]] size_t v16 = 40;
  [[maybe_unused]] size_t v17 = 48;
  [[maybe_unused]] size_t v18 = 56;
  [[maybe_unused]] size_t v19 = 9;
  [[maybe_unused]] size_t v20 = 10;
  [[maybe_unused]] size_t v21 = 11;
  [[maybe_unused]] size_t v22 = 12;
  [[maybe_unused]] size_t v23 = 13;
  [[maybe_unused]] size_t v24 = 14;
  [[maybe_unused]] size_t v25 = 15;
  [[maybe_unused]] size_t v26 = 17;
  [[maybe_unused]] size_t v27 = 18;
  [[maybe_unused]] size_t v28 = 19;
  [[maybe_unused]] size_t v29 = 20;
  [[maybe_unused]] size_t v30 = 21;
  [[maybe_unused]] size_t v31 = 22;
  [[maybe_unused]] size_t v32 = 23;
  [[maybe_unused]] size_t v33 = 25;
  [[maybe_unused]] size_t v34 = 26;
  [[maybe_unused]] size_t v35 = 27;
  [[maybe_unused]] size_t v36 = 28;
  [[maybe_unused]] size_t v37 = 29;
  [[maybe_unused]] size_t v38 = 30;
  [[maybe_unused]] size_t v39 = 31;
  [[maybe_unused]] size_t v40 = 33;
  [[maybe_unused]] size_t v41 = 34;
  [[maybe_unused]] size_t v42 = 35;
  [[maybe_unused]] size_t v43 = 36;
  [[maybe_unused]] size_t v44 = 37;
  [[maybe_unused]] size_t v45 = 38;
  [[maybe_unused]] size_t v46 = 39;
  [[maybe_unused]] size_t v47 = 41;
  [[maybe_unused]] size_t v48 = 42;
  [[maybe_unused]] size_t v49 = 43;
  [[maybe_unused]] size_t v50 = 44;
  [[maybe_unused]] size_t v51 = 45;
  [[maybe_unused]] size_t v52 = 46;
  [[maybe_unused]] size_t v53 = 47;
  [[maybe_unused]] size_t v54 = 49;
  [[maybe_unused]] size_t v55 = 50;
  [[maybe_unused]] size_t v56 = 51;
  [[maybe_unused]] size_t v57 = 52;
  [[maybe_unused]] size_t v58 = 53;
  [[maybe_unused]] size_t v59 = 54;
  [[maybe_unused]] size_t v60 = 55;
  [[maybe_unused]] size_t v61 = 57;
  [[maybe_unused]] size_t v62 = 58;
  [[maybe_unused]] size_t v63 = 59;
  [[maybe_unused]] size_t v64 = 60;
  [[maybe_unused]] size_t v65 = 61;
  [[maybe_unused]] size_t v66 = 62;
  [[maybe_unused]] size_t v67 = 63;
  Plaintext pt = v2[0];
  const auto& ct = v0[0];
  const auto& digit_decomp = cc->EvalFastRotationPrecompute(ct);
  auto ct1 = cc->EvalMult(ct, pt);
  Plaintext pt1 = v2[1];
  std::vector<CiphertextT> v68(7);
  Plaintext pt2 = v2[2];
  Plaintext pt3 = v2[3];
  Plaintext pt4 = v2[4];
  Plaintext pt5 = v2[5];
  Plaintext pt6 = v2[6];
  Plaintext pt7 = v2[7];
  Plaintext pt8 = v2[8];
  auto ct2 = cc->EvalMult(ct, pt8);
  Plaintext pt9 = v2[9];
  Plaintext pt10 = v2[10];
  Plaintext pt11 = v2[11];
  Plaintext pt12 = v2[12];
  Plaintext pt13 = v2[13];
  Plaintext pt14 = v2[14];
  Plaintext pt15 = v2[15];
  Plaintext pt16 = v2[16];
  auto ct3 = cc->EvalMult(ct, pt16);
  Plaintext pt17 = v2[17];
  Plaintext pt18 = v2[18];
  Plaintext pt19 = v2[19];
  Plaintext pt20 = v2[20];
  Plaintext pt21 = v2[21];
  Plaintext pt22 = v2[22];
  Plaintext pt23 = v2[23];
  Plaintext pt24 = v2[24];
  auto ct4 = cc->EvalMult(ct, pt24);
  Plaintext pt25 = v2[25];
  Plaintext pt26 = v2[26];
  Plaintext pt27 = v2[27];
  Plaintext pt28 = v2[28];
  Plaintext pt29 = v2[29];
  Plaintext pt30 = v2[30];
  Plaintext pt31 = v2[31];
  Plaintext pt32 = v2[32];
  auto ct5 = cc->EvalMult(ct, pt32);
  Plaintext pt33 = v2[33];
  Plaintext pt34 = v2[34];
  Plaintext pt35 = v2[35];
  Plaintext pt36 = v2[36];
  Plaintext pt37 = v2[37];
  Plaintext pt38 = v2[38];
  Plaintext pt39 = v2[39];
  Plaintext pt40 = v2[40];
  auto ct6 = cc->EvalMult(ct, pt40);
  Plaintext pt41 = v2[41];
  Plaintext pt42 = v2[42];
  Plaintext pt43 = v2[43];
  Plaintext pt44 = v2[44];
  Plaintext pt45 = v2[45];
  Plaintext pt46 = v2[46];
  Plaintext pt47 = v2[47];
  Plaintext pt48 = v2[48];
  auto ct7 = cc->EvalMult(ct, pt48);
  Plaintext pt49 = v2[49];
  Plaintext pt50 = v2[50];
  Plaintext pt51 = v2[51];
  Plaintext pt52 = v2[52];
  Plaintext pt53 = v2[53];
  Plaintext pt54 = v2[54];
  Plaintext pt55 = v2[55];
  Plaintext pt56 = v2[56];
  auto ct8 = cc->EvalMult(ct, pt56);
  Plaintext pt57 = v2[57];
  Plaintext pt58 = v2[58];
  Plaintext pt59 = v2[59];
  Plaintext pt60 = v2[60];
  Plaintext pt61 = v2[61];
  Plaintext pt62 = v2[62];
  Plaintext pt63 = v2[63];
  std::vector<CiphertextT> v69(1);
  #pragma omp parallel for
  for (auto v71 = 0; v71 < 7; ++v71) {
    size_t v73 = v3[v71];
    const auto& ct9 = cc->EvalFastRotation(ct, v73, 2 * cc->GetRingDimension(), digit_decomp);
    const std::vector<CiphertextT> v74 = {ct9};
    v68[v71] = v74[0];
  }
  const auto& ct10 = v68[0];
  const auto& ct11 = v68[1];
  const auto& ct12 = v68[2];
  const auto& ct13 = v68[3];
  const auto& ct14 = v68[4];
  const auto& ct15 = v68[5];
  const auto& ct16 = v68[6];
  const auto& ct17 = cc->EvalMult(ct16, pt2);
  auto ct18 = cc->EvalMult(ct14, pt3);
  const auto& ct19 = cc->EvalMult(ct11, pt4);
  auto ct20 = cc->EvalMult(ct10, pt5);
  const auto& ct21 = cc->EvalMult(ct13, pt6);
  auto ct22 = cc->EvalMult(ct12, pt7);
  const auto& ct23 = cc->EvalMult(ct15, pt9);
  auto ct24 = cc->EvalMult(ct16, pt10);
  const auto& ct25 = cc->EvalMult(ct14, pt11);
  auto ct26 = cc->EvalMult(ct11, pt12);
  const auto& ct27 = cc->EvalMult(ct10, pt13);
  auto ct28 = cc->EvalMult(ct13, pt14);
  const auto& ct29 = cc->EvalMult(ct12, pt15);
  cc->EvalAddInPlace(ct2, ct23);
  cc->EvalAddInPlace(ct24, ct25);
  cc->EvalAddInPlace(ct2, ct24);
  cc->EvalAddInPlace(ct26, ct27);
  cc->EvalAddInPlace(ct28, ct29);
  cc->EvalAddInPlace(ct26, ct28);
  cc->EvalAddInPlace(ct2, ct26);
  const auto& ct37 = cc->EvalRotate(ct2, 8);
  const auto& ct38 = cc->EvalMult(ct15, pt17);
  auto ct39 = cc->EvalMult(ct16, pt18);
  const auto& ct40 = cc->EvalMult(ct14, pt19);
  auto ct41 = cc->EvalMult(ct11, pt20);
  const auto& ct42 = cc->EvalMult(ct10, pt21);
  auto ct43 = cc->EvalMult(ct13, pt22);
  const auto& ct44 = cc->EvalMult(ct12, pt23);
  cc->EvalAddInPlace(ct3, ct38);
  cc->EvalAddInPlace(ct39, ct40);
  cc->EvalAddInPlace(ct3, ct39);
  cc->EvalAddInPlace(ct41, ct42);
  cc->EvalAddInPlace(ct43, ct44);
  cc->EvalAddInPlace(ct41, ct43);
  cc->EvalAddInPlace(ct3, ct41);
  auto ct52 = cc->EvalRotate(ct3, 16);
  const auto& ct53 = cc->EvalMult(ct15, pt25);
  auto ct54 = cc->EvalMult(ct16, pt26);
  const auto& ct55 = cc->EvalMult(ct14, pt27);
  auto ct56 = cc->EvalMult(ct11, pt28);
  const auto& ct57 = cc->EvalMult(ct10, pt29);
  auto ct58 = cc->EvalMult(ct13, pt30);
  const auto& ct59 = cc->EvalMult(ct12, pt31);
  cc->EvalAddInPlace(ct4, ct53);
  cc->EvalAddInPlace(ct54, ct55);
  cc->EvalAddInPlace(ct4, ct54);
  cc->EvalAddInPlace(ct56, ct57);
  cc->EvalAddInPlace(ct58, ct59);
  cc->EvalAddInPlace(ct56, ct58);
  cc->EvalAddInPlace(ct4, ct56);
  const auto& ct67 = cc->EvalRotate(ct4, 24);
  const auto& ct68 = cc->EvalMult(ct15, pt33);
  auto ct69 = cc->EvalMult(ct16, pt34);
  const auto& ct70 = cc->EvalMult(ct14, pt35);
  auto ct71 = cc->EvalMult(ct11, pt36);
  const auto& ct72 = cc->EvalMult(ct10, pt37);
  auto ct73 = cc->EvalMult(ct13, pt38);
  const auto& ct74 = cc->EvalMult(ct12, pt39);
  cc->EvalAddInPlace(ct5, ct68);
  cc->EvalAddInPlace(ct69, ct70);
  cc->EvalAddInPlace(ct5, ct69);
  cc->EvalAddInPlace(ct71, ct72);
  cc->EvalAddInPlace(ct73, ct74);
  cc->EvalAddInPlace(ct71, ct73);
  cc->EvalAddInPlace(ct5, ct71);
  auto ct82 = cc->EvalRotate(ct5, 32);
  const auto& ct83 = cc->EvalMult(ct15, pt41);
  auto ct84 = cc->EvalMult(ct16, pt42);
  const auto& ct85 = cc->EvalMult(ct14, pt43);
  auto ct86 = cc->EvalMult(ct11, pt44);
  const auto& ct87 = cc->EvalMult(ct10, pt45);
  auto ct88 = cc->EvalMult(ct13, pt46);
  const auto& ct89 = cc->EvalMult(ct12, pt47);
  cc->EvalAddInPlace(ct6, ct83);
  cc->EvalAddInPlace(ct84, ct85);
  cc->EvalAddInPlace(ct6, ct84);
  cc->EvalAddInPlace(ct86, ct87);
  cc->EvalAddInPlace(ct88, ct89);
  cc->EvalAddInPlace(ct86, ct88);
  cc->EvalAddInPlace(ct6, ct86);
  const auto& ct97 = cc->EvalRotate(ct6, 40);
  const auto& ct98 = cc->EvalMult(ct15, pt49);
  auto ct99 = cc->EvalMult(ct16, pt50);
  const auto& ct100 = cc->EvalMult(ct14, pt51);
  auto ct101 = cc->EvalMult(ct11, pt52);
  const auto& ct102 = cc->EvalMult(ct10, pt53);
  auto ct103 = cc->EvalMult(ct13, pt54);
  const auto& ct104 = cc->EvalMult(ct12, pt55);
  cc->EvalAddInPlace(ct7, ct98);
  cc->EvalAddInPlace(ct99, ct100);
  cc->EvalAddInPlace(ct7, ct99);
  cc->EvalAddInPlace(ct101, ct102);
  cc->EvalAddInPlace(ct103, ct104);
  cc->EvalAddInPlace(ct101, ct103);
  cc->EvalAddInPlace(ct7, ct101);
  auto ct112 = cc->EvalRotate(ct7, 48);
  const auto& ct113 = cc->EvalMult(ct15, pt57);
  auto ct114 = cc->EvalMult(ct16, pt58);
  const auto& ct115 = cc->EvalMult(ct14, pt59);
  auto ct116 = cc->EvalMult(ct11, pt60);
  const auto& ct117 = cc->EvalMult(ct10, pt61);
  auto ct118 = cc->EvalMult(ct13, pt62);
  const auto& ct119 = cc->EvalMult(ct12, pt63);
  cc->EvalAddInPlace(ct8, ct113);
  cc->EvalAddInPlace(ct114, ct115);
  cc->EvalAddInPlace(ct8, ct114);
  cc->EvalAddInPlace(ct116, ct117);
  cc->EvalAddInPlace(ct118, ct119);
  cc->EvalAddInPlace(ct116, ct118);
  cc->EvalAddInPlace(ct8, ct116);
  const auto& ct127 = cc->EvalRotate(ct8, 56);
  cc->EvalAddInPlace(ct18, ct19);
  cc->EvalAddInPlace(ct20, ct21);
  cc->EvalAddInPlace(ct18, ct20);
  cc->EvalAddInPlace(ct22, ct37);
  cc->EvalAddInPlace(ct52, ct67);
  cc->EvalAddInPlace(ct22, ct52);
  cc->EvalAddInPlace(ct82, ct97);
  cc->EvalAddInPlace(ct112, ct127);
  cc->EvalAddInPlace(ct82, ct112);
  cc->EvalAddInPlace(ct22, ct82);
  const auto& ct138 = cc->EvalMult(ct15, pt1);
  cc->EvalAddInPlace(ct1, ct138);
  cc->EvalAddInPlace(ct1, ct17);
  cc->EvalAddInPlace(ct1, ct18);
  cc->EvalAddInPlace(ct1, ct22);
  cc->ModReduceInPlace(ct1);
  v69[0] = ct1;
  return v69;
}
std::vector<CiphertextT> matvec_roll(CryptoContextT cc, std::vector<CiphertextT> v0, std::vector<float> v1) {
  const auto& v2 = matvec_roll__preprocessing(cc, v1);
  const auto& v3 = matvec_roll__preprocessed(cc, v0, v1, v2);
  return v3;
}
std::vector<CiphertextT> matvec_roll__encrypt__arg0(CryptoContextT cc, std::vector<float> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<float> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<float> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    float v10 = v0[v9 + 64 * (0)];
    v6[v9 + 64 * (0)] = v10;
  }
  std::vector<float> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v6[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
    }
  }
  std::vector<double> v13(std::begin(v12), std::end(v12));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v13;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (auto i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v13[i % v13.size()]);
  }
  auto pt = cc->MakeCKKSPackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v14 = {ct};
  return v14;
}
std::vector<float> matvec_roll__decrypt__result0(CryptoContextT cc, std::vector<CiphertextT> v0, PrivateKeyT sk) {
  std::vector<float> v1(64, 0);
  [[maybe_unused]] int32_t v2 = 0;
  [[maybe_unused]] int32_t v3 = 63;
  [[maybe_unused]] int32_t v4 = 1;
  [[maybe_unused]] int32_t v5 = 64;
  [[maybe_unused]] size_t v6 = 0;
  const auto& ct = v0[0];
  PlaintextT pt;
  cc->Decrypt(sk, ct, &pt);
  pt->SetLength(64);
  const auto& v7_cast = pt->GetCKKSPackedValue();
  std::vector<float> v7(v7_cast.size());
  std::transform(std::begin(v7_cast), std::end(v7_cast), std::begin(v7), [](const std::complex<double>& c) { return c.real(); });
  std::vector<float> v8 = v1;
  for (auto v9 = 0; v9 < 64; v9 += 1) {
    int32_t v11 = v3 - v9;
    size_t v12 = static_cast<size_t>(v11);
    float v13 = v7[v12 + 64 * (0)];
    v8[v12 + 64 * (0)] = v13;
  }
  return v8;
}
CryptoContextT matvec_roll__generate_crypto_context() {
  CCParamsT params;
  params.SetMultiplicativeDepth(1);
  params.SetFirstModSize(55);
  params.SetScalingModSize(45);
  params.SetKeySwitchTechnique(HYBRID);
  CryptoContextT cc = GenCryptoContext(params);
  cc->Enable(PKE);
  cc->Enable(KEYSWITCH);
  cc->Enable(LEVELEDSHE);
  return cc;
}
CryptoContextT matvec_roll__configure_crypto_context(CryptoContextT cc, PrivateKeyT sk) {
  cc->EvalRotateKeyGen(sk, {7, 40, 2, 16, 4, 56, 6, 32, 1, 8, 3, 48, 24, 5});
  return cc;
}
