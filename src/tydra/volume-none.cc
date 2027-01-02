// SPDX-License-Identifier: Apache-2.0
// Copyright 2026-Present Light Transport Entertainment Inc.
//
// Volume data of a native build with LIGHTUSD_TYDRA_TOOLS=OFF, which has no
// OpenVDB reader and no image decoder. Linked in place of volume-field.cc,
// usdVol.cc and materialx-volume.cc: a Volume converts with its fields left out
// and one warning for each, and a MaterialX volume graph has no evaluator.
#include <utility>

#include "materialx.hh"
#include "vol/volume-field.hh"

namespace lightusd {
namespace tydra {
namespace vol {
namespace {

bool Unavailable(const std::string &what, std::string *err) {
  if (err) *err = what + ": this build has no OpenVDB reader";
  return false;
}

}  // namespace

struct FieldCache::SparseGrid {};

FieldCache::FieldCache(AssetReader reader, size_t max_bytes)
    : default_reader_(!reader), reader_(std::move(reader)), max_bytes_(max_bytes) {}
FieldCache::~FieldCache() = default;

bool FieldCache::Resolve(const FieldRequest &request, ResolvedField *, std::string *err) {
  return Unavailable(request.field_prim, err);
}

const usdVol::VDBGrid *FieldCache::Dense(const ResolvedField &field,
                                         const usdVol::VDBReadOptions &, std::string *,
                                         std::string *err) {
  Unavailable(field.request.field_prim, err);
  return nullptr;
}

bool FieldCache::TakeDense(const ResolvedField &field, const usdVol::VDBReadOptions &,
                           usdVol::VDBGrid *, std::string *, std::string *err) {
  return Unavailable(field.request.field_prim, err);
}

size_t FieldCache::GridCount(const std::string &) { return 0; }

const std::vector<uint8_t> *FieldCache::NanoVDB(const ResolvedField &field,
                                                usdVol::VDBNanoVDBInfo *, std::string *err) {
  Unavailable(field.request.field_prim, err);
  return nullptr;
}

bool FieldCache::SampleWorld(const ResolvedField &field, const double *, size_t, bool,
                             std::vector<float> *, int *, std::string *err) {
  return Unavailable(field.request.field_prim, err);
}

bool FieldCache::MeshLevelSet(const ResolvedField &field, size_t, std::vector<float> *,
                              std::vector<int32_t> *, std::string *err) {
  return Unavailable(field.request.field_prim, err);
}

bool ReadFileAsset(const std::string &path, std::vector<uint8_t> *, std::string *err) {
  return Unavailable(path, err);
}

// No field resolves, so none has bounds.
bool FieldsWorldBounds(const std::vector<ResolvedField> &, double *, double *) { return false; }

bool ResolveWithFirstGridFallback(FieldCache &cache, const FieldRequest &request,
                                  const FieldFilter &, ResolvedField *out, std::string *err) {
  return cache.Resolve(request, out, err);
}

}  // namespace vol

namespace {
const char kNoVolumeEvaluator[] = "this build has no MaterialX volume evaluator";
}  // namespace

struct MtlxVolumeEvaluator::Impl {
  std::string error = kNoVolumeEvaluator;
};

MtlxVolumeEvaluator::MtlxVolumeEvaluator(std::unique_ptr<Impl> impl)
    : impl_(std::move(impl)) {}
MtlxVolumeEvaluator::~MtlxVolumeEvaluator() = default;
const std::string &MtlxVolumeEvaluator::GetError() const { return impl_->error; }
bool MtlxVolumeEvaluator::Evaluate(const MtlxVolumeContext &, MtlxVolumeSample *) {
  return false;
}
bool MtlxVolumeEvaluator::EvaluateWithFields(const RenderVolume &, vol::FieldCache &,
                                             const MtlxVolumeContext &, MtlxVolumeSample *) {
  return false;
}

std::unique_ptr<MtlxVolumeEvaluator> MtlxConverter::CreateVolumeEvaluator(
    const std::string &, const std::string &, const std::string &) {
  error_ = kNoVolumeEvaluator;
  return nullptr;
}
std::unique_ptr<MtlxVolumeEvaluator> MtlxConverter::CreateVolumeEvaluator(const RenderVolume &) {
  error_ = kNoVolumeEvaluator;
  return nullptr;
}
bool MtlxConverter::EvaluateVolumeMaterial(const std::string &, const std::string &,
                                           const float[2], MtlxVolumeSample *,
                                           const std::string &) {
  error_ = kNoVolumeEvaluator;
  return false;
}
bool MtlxConverter::EvaluateVolumeMaterial(const std::string &, const std::string &,
                                           const MtlxVolumeContext &, MtlxVolumeSample *,
                                           const std::string &) {
  error_ = kNoVolumeEvaluator;
  return false;
}

}  // namespace tydra
}  // namespace lightusd
