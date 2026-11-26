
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

std::vector<float> _assign_layout_11939575172182836013(std::vector<float> v0) {
  [[maybe_unused]] int32_t v1 = 1;
  [[maybe_unused]] int32_t v2 = 0;
  std::vector<float> v3(4096, 0);
  [[maybe_unused]] int32_t v4 = 64;
  std::vector<float> v5 = v3;
  for (auto v6 = 0; v6 < 64; v6 += 1) {
    for (auto v9 = 0; v9 < 64; v9 += 1) {
      int32_t v11 = v2 - v6;
      int32_t v12 = v11 + v9;
      int32_t v13 = v12 + v4;
      int32_t v14 = (v13 / v4) - ((v13 % v4 != 0) && ((v13 < 0) != (v4 < 0)));
      int32_t v15 = v14 * v4;
      int32_t v16 = v13 - v15;
      size_t v17 = static_cast<size_t>(v6);
      size_t v18 = static_cast<size_t>(v9);
      float v19 = v0[v18 + 64 * (v17)];
      size_t v20 = static_cast<size_t>(v16);
      v5[v17 + 64 * (v20)] = v19;
    }
  }
  return v5;
}
std::vector<Plaintext> matvec__preprocessing(CryptoContextT cc, std::vector<float> v0) {
  [[maybe_unused]] size_t v1 = -8;
  [[maybe_unused]] size_t v2 = 64;
  [[maybe_unused]] size_t v3 = 1;
  [[maybe_unused]] size_t v4 = 8;
  [[maybe_unused]] size_t v5 = 0;
  [[maybe_unused]] size_t v6 = 7;
  std::vector<double> v7(64, 0);
  [[maybe_unused]] size_t v8 = 15;
  [[maybe_unused]] size_t v9 = 22;
  std::vector<Plaintext> v10(72);
  const auto& v11 = _assign_layout_11939575172182836013(v0);
  std::vector<float> v12(1 * 64);
  for (int64_t v12_i0 = 0; v12_i0 < 1; ++v12_i0) {
    for (int64_t v12_i1 = 0; v12_i1 < 64; ++v12_i1) {
      v12[v12_i1 + 64 * (v12_i0)] = v11[0 + v12_i1 * 1 + 64 * (0 + v12_i0 * 1)];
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
  v10[0] = pt;
  auto pt1_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt1_filled = v7;
  pt1_filled.clear();
  pt1_filled.reserve(pt1_filled_n);
  for (auto i = 0; i < pt1_filled_n; ++i) {
    pt1_filled.push_back(v7[i % v7.size()]);
  }
  auto pt1 = cc->MakeCKKSPackedPlaintext(pt1_filled);
  v10[1] = pt1;
  for (auto v14 = 1; v14 < 8; v14 += 1) {
    bool v15 = v14 < v2;
    if (v15) {
      std::vector<float> v16(1 * 64);
      for (int64_t v16_i0 = 0; v16_i0 < 1; ++v16_i0) {
        for (int64_t v16_i1 = 0; v16_i1 < 64; ++v16_i1) {
          v16[v16_i1 + 64 * (v16_i0)] = v11[0 + v16_i1 * 1 + 64 * (v14 + v16_i0 * 1)];
        }
      }
      std::vector<double> v17(std::begin(v16), std::end(v16));
      auto pt2_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
      auto pt2_filled = v17;
      pt2_filled.clear();
      pt2_filled.reserve(pt2_filled_n);
      for (auto i = 0; i < pt2_filled_n; ++i) {
        pt2_filled.push_back(v17[i % v17.size()]);
      }
      auto pt2 = cc->MakeCKKSPackedPlaintext(pt2_filled);
      size_t v18 = v14 + v3;
      v10[v18] = pt2;
    }
  }
  for (auto v19 = 1; v19 < 8; v19 += 1) {
    size_t v20 = v19 * v4;
    bool v21 = v20 < v2;
    if (v21) {
      std::vector<float> v22(1 * 64);
      for (int64_t v22_i0 = 0; v22_i0 < 1; ++v22_i0) {
        for (int64_t v22_i1 = 0; v22_i1 < 64; ++v22_i1) {
          v22[v22_i1 + 64 * (v22_i0)] = v11[0 + v22_i1 * 1 + 64 * (v20 + v22_i0 * 1)];
        }
      }
      size_t v23 = v19 * v1;
      size_t v24 = v23 % v2;
      size_t v25 = v24 + v2;
      size_t v26 = v25 % v2;
      size_t v27 = v2 - v26;
      std::vector<float> v28(1 * v26);
      for (int64_t v28_i0 = 0; v28_i0 < 1; ++v28_i0) {
        for (int64_t v28_i1 = 0; v28_i1 < v26; ++v28_i1) {
          v28[v28_i1 + v26 * (v28_i0)] = v11[0 + v28_i1 * 1 + 64 * (v20 + v28_i0 * 1)];
        }
      }
      std::vector<float> v29(1 * v27);
      for (int64_t v29_i0 = 0; v29_i0 < 1; ++v29_i0) {
        for (int64_t v29_i1 = 0; v29_i1 < v27; ++v29_i1) {
          v29[v29_i1 + v27 * (v29_i0)] = v11[v26 + v29_i1 * 1 + 64 * (v20 + v29_i0 * 1)];
        }
      }
      std::vector<float> v30(v22);
      int64_t v28_0 = 0;
      for (int64_t v22_0 = 0; v22_0 < 0 + 1 * 1; v22_0 += 1) {
        int64_t v28_1 = 0;
        for (int64_t v22_1 = v27; v22_1 < v27 + v26 * 1; v22_1 += 1) {
          v30[v22_1 + 64 * (v22_0)] = v28[v28_1 + v26 * (v28_0)];
          v28_1 += 1;
        }
        v28_0 += 1;
      }
      std::vector<float> v31(v30);
      int64_t v29_0 = 0;
      for (int64_t v30_0 = 0; v30_0 < 0 + 1 * 1; v30_0 += 1) {
        int64_t v29_1 = 0;
        for (int64_t v30_1 = 0; v30_1 < 0 + v27 * 1; v30_1 += 1) {
          v31[v30_1 + 64 * (v30_0)] = v29[v29_1 + v27 * (v29_0)];
          v29_1 += 1;
        }
        v29_0 += 1;
      }
      std::vector<float> v32(1 * 64);
      for (int64_t v32_i0 = 0; v32_i0 < 1; ++v32_i0) {
        for (int64_t v32_i1 = 0; v32_i1 < 64; ++v32_i1) {
          v32[v32_i1 + 64 * (v32_i0)] = v31[0 + v32_i1 * 1 + 64 * (0 + v32_i0 * 1)];
        }
      }
      std::vector<double> v33(std::begin(v32), std::end(v32));
      auto pt3_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
      auto pt3_filled = v33;
      pt3_filled.clear();
      pt3_filled.reserve(pt3_filled_n);
      for (auto i = 0; i < pt3_filled_n; ++i) {
        pt3_filled.push_back(v33[i % v33.size()]);
      }
      auto pt3 = cc->MakeCKKSPackedPlaintext(pt3_filled);
      size_t v34 = v19 + v4;
      v10[v34] = pt3;
    } else {
      size_t v35 = v19 + v8;
      v10[v35] = pt1;
    }
    for (auto v36 = 1; v36 < 8; v36 += 1) {
      size_t v37 = v36 + v20;
      bool v38 = v37 < v2;
      if (v38) {
        std::vector<float> v39(1 * 64);
        for (int64_t v39_i0 = 0; v39_i0 < 1; ++v39_i0) {
          for (int64_t v39_i1 = 0; v39_i1 < 64; ++v39_i1) {
            v39[v39_i1 + 64 * (v39_i0)] = v11[0 + v39_i1 * 1 + 64 * (v37 + v39_i0 * 1)];
          }
        }
        size_t v40 = v19 * v1;
        size_t v41 = v40 % v2;
        size_t v42 = v41 + v2;
        size_t v43 = v42 % v2;
        size_t v44 = v2 - v43;
        std::vector<float> v45(1 * v43);
        for (int64_t v45_i0 = 0; v45_i0 < 1; ++v45_i0) {
          for (int64_t v45_i1 = 0; v45_i1 < v43; ++v45_i1) {
            v45[v45_i1 + v43 * (v45_i0)] = v11[0 + v45_i1 * 1 + 64 * (v37 + v45_i0 * 1)];
          }
        }
        std::vector<float> v46(1 * v44);
        for (int64_t v46_i0 = 0; v46_i0 < 1; ++v46_i0) {
          for (int64_t v46_i1 = 0; v46_i1 < v44; ++v46_i1) {
            v46[v46_i1 + v44 * (v46_i0)] = v11[v43 + v46_i1 * 1 + 64 * (v37 + v46_i0 * 1)];
          }
        }
        std::vector<float> v47(v39);
        int64_t v45_0 = 0;
        for (int64_t v39_0 = 0; v39_0 < 0 + 1 * 1; v39_0 += 1) {
          int64_t v45_1 = 0;
          for (int64_t v39_1 = v44; v39_1 < v44 + v43 * 1; v39_1 += 1) {
            v47[v39_1 + 64 * (v39_0)] = v45[v45_1 + v43 * (v45_0)];
            v45_1 += 1;
          }
          v45_0 += 1;
        }
        std::vector<float> v48(v47);
        int64_t v46_0 = 0;
        for (int64_t v47_0 = 0; v47_0 < 0 + 1 * 1; v47_0 += 1) {
          int64_t v46_1 = 0;
          for (int64_t v47_1 = 0; v47_1 < 0 + v44 * 1; v47_1 += 1) {
            v48[v47_1 + 64 * (v47_0)] = v46[v46_1 + v44 * (v46_0)];
            v46_1 += 1;
          }
          v46_0 += 1;
        }
        std::vector<float> v49(1 * 64);
        for (int64_t v49_i0 = 0; v49_i0 < 1; ++v49_i0) {
          for (int64_t v49_i1 = 0; v49_i1 < 64; ++v49_i1) {
            v49[v49_i1 + 64 * (v49_i0)] = v48[0 + v49_i1 * 1 + 64 * (0 + v49_i0 * 1)];
          }
        }
        std::vector<double> v50(std::begin(v49), std::end(v49));
        auto pt4_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
        auto pt4_filled = v50;
        pt4_filled.clear();
        pt4_filled.reserve(pt4_filled_n);
        for (auto i = 0; i < pt4_filled_n; ++i) {
          pt4_filled.push_back(v50[i % v50.size()]);
        }
        auto pt4 = cc->MakeCKKSPackedPlaintext(pt4_filled);
        size_t v51 = v36 + v9;
        size_t v52 = v19 - v3;
        size_t v53 = v52 * v6;
        size_t v54 = v51 + v53;
        v10[v54] = pt4;
      }
    }
  }
  return v10;
}
std::vector<CiphertextT> matvec__preprocessed(CryptoContextT cc, std::vector<float> v0, std::vector<CiphertextT> v1, const std::vector<CiphertextT>& v2, const std::vector<Plaintext>& v3) {
  [[maybe_unused]] size_t v4 = 8;
  [[maybe_unused]] size_t v5 = 1;
  [[maybe_unused]] size_t v6 = 64;
  [[maybe_unused]] size_t v7 = 7;
  [[maybe_unused]] size_t v8 = 15;
  [[maybe_unused]] size_t v9 = 22;
  [[maybe_unused]] size_t v10 = 0;
  const auto& ct = v2[0];
  std::vector<CiphertextT> v11(8);
  std::vector<CiphertextT> v12(v11);
  std::copy(v1.begin(), v1.end(), v12.begin() + 0);
  std::vector<CiphertextT> v13 = v12;
  for (auto v14 = 1; v14 < 8; v14 += 1) {
    std::vector<CiphertextT> v16(1);
    const auto& ct1 = v1[0];
    const auto& ct2 = cc->EvalRotate(ct1, v14);
    v16[0] = ct2;
    std::copy(v16.begin(), v16.end(), v13.begin() + v14);
  }
  Plaintext pt = v3[0];
  const auto& ct3 = v13[0];
  auto ct4 = cc->EvalMult(ct3, pt);
  Plaintext pt1 = v3[1];
  std::vector<CiphertextT> v19(1);
  cc->EvalAddInPlace(ct4, pt1);
  v19[0] = ct4;
  std::vector<CiphertextT> v21 = v19;
  for (auto v22 = 1; v22 < 8; v22 += 1) {
    bool v24 = v22 < v6;
    if (v24) {
      size_t v26 = v22 + v5;
      Plaintext pt2 = v3[v26];
      const auto& ct6 = v13[v22];
      const auto& ct7 = cc->EvalMult(ct6, pt2);
      auto ct8 = v21[0];
      cc->EvalAddInPlace(ct8, ct7);
      v19[0] = ct8;
    } else {
    }
  }
  auto ct10 = v21[0];
  cc->EvalAddInPlace(ct10, pt1);
  v19[0] = ct10;
  std::vector<CiphertextT> v29 = v19;
  for (auto v30 = 1; v30 < 8; v30 += 1) {
    size_t v32 = v30 * v4;
    bool v33 = v32 < v6;
    if (v33) {
      size_t v35 = v30 + v4;
      Plaintext pt3 = v3[v35];
      auto ct12 = cc->EvalMult(ct3, pt3);
      cc->EvalAddInPlace(ct12, pt1);
      v19[0] = ct12;
    } else {
      size_t v37 = v30 + v8;
      Plaintext pt4 = v3[v37];
      std::vector<CiphertextT> v38(1, ct);
      auto ct14 = v38[0];
      cc->EvalAddInPlace(ct14, pt4);
      v19[0] = ct14;
    }
    std::vector<CiphertextT> v40 = v19;
    for (auto v41 = 1; v41 < 8; v41 += 1) {
      size_t v43 = v41 + v32;
      bool v44 = v43 < v6;
      if (v44) {
        size_t v46 = v41 + v9;
        size_t v47 = v30 - v5;
        size_t v48 = v47 * v7;
        size_t v49 = v46 + v48;
        Plaintext pt5 = v3[v49];
        const auto& ct16 = v13[v41];
        const auto& ct17 = cc->EvalMult(ct16, pt5);
        auto ct18 = v40[0];
        cc->EvalAddInPlace(ct18, ct17);
        v19[0] = ct18;
      } else {
      }
    }
    const auto& ct20 = v40[0];
    const auto& ct21 = cc->EvalRotate(ct20, v32);
    auto ct22 = v29[0];
    cc->EvalAddInPlace(ct22, ct21);
    v19[0] = ct22;
  }
  auto ct24 = v29[0];
  cc->ModReduceInPlace(ct24);
  v19[0] = ct24;
  return v19;
}
std::vector<CiphertextT> matvec(CryptoContextT cc, std::vector<float> v0, std::vector<CiphertextT> v1, const std::vector<CiphertextT>& v2) {
  const auto& v3 = matvec__preprocessing(cc, v0);
  const auto& v4 = matvec__preprocessed(cc, v0, v1, v2, v3);
  return v4;
}
std::vector<CiphertextT> matvec__encrypt__zeros(CryptoContextT cc, PublicKeyT pk) {
  [[maybe_unused]] size_t v0 = 0;
  std::vector<double> v1(64, 0);
  std::vector<CiphertextT> v2(1);
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v1;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (auto i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v1[i % v1.size()]);
  }
  auto pt = cc->MakeCKKSPackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  v2[0] = ct;
  return v2;
}
std::vector<CiphertextT> matvec__encrypt__arg1(CryptoContextT cc, std::vector<float> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 64;
  [[maybe_unused]] int32_t v2 = 1;
  [[maybe_unused]] int32_t v3 = 0;
  std::vector<float> v4(64, 0);
  [[maybe_unused]] size_t v5 = 0;
  std::vector<float> v6 = v4;
  for (auto v7 = 0; v7 < 64; v7 += 1) {
    size_t v9 = static_cast<size_t>(v7);
    float v10 = v0[v9];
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
std::vector<float> matvec__decrypt__result0(CryptoContextT cc, std::vector<CiphertextT> v0, PrivateKeyT sk) {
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
    v8[v12] = v13;
  }
  return v8;
}
CryptoContextT matvec__generate_crypto_context() {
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
CryptoContextT matvec__configure_crypto_context(CryptoContextT cc, PrivateKeyT sk) {
  cc->EvalRotateKeyGen(sk, {7, 40, 2, 16, 4, 56, 6, 32, 1, 8, 3, 48, 24, 5});
  return cc;
}
