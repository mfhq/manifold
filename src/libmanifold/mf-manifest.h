/*
 * Copyright (C) 2025-2026 Matthias Klumpp <matthias@tenstral.net>
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#pragma once

#if !defined(__MANIFOLD_H_INSIDE__) && !defined(MF_COMPILATION)
#error "Only <manifold.h> can be included directly."
#endif

#include <stdint.h>
#include <glib-object.h>

#include "mf-component.h"

G_BEGIN_DECLS

typedef struct _MfIntegration MfIntegration;

/**
 * MfChecksumKind:
 * @MF_CHECKSUM_KIND_UNKNOWN: Unknown checksum kind.
 * @MF_CHECKSUM_KIND_BLAKE3: BLAKE3.
 * @MF_CHECKSUM_KIND_SHA256: SHA-256.
 *
 * Kinds of checksums we support for files.
 */
typedef enum {
    MF_CHECKSUM_KIND_UNKNOWN,
    MF_CHECKSUM_KIND_BLAKE3,
    MF_CHECKSUM_KIND_SHA256,
    /*< private >*/
    MF_CHECKSUM_KIND_LAST
} MfChecksumKind;

const char    *mf_checksum_kind_to_string(MfChecksumKind kind);
MfChecksumKind mf_checksum_kind_from_string(const char *kind_str);

/**
 * MfPermission:
 * @MF_PERMISSION_UNKNOWN: Unknown permission.
 * @MF_PERMISSION_HOST_COMMANDS: Run programs of the host system.
 * @MF_PERMISSION_HOST_TMP: Share `/tmp` with the host system, instead of using a private one.
 * @MF_PERMISSION_SYSTEM_SERVICES: Install units of the systemd system manager on the host.
 * @MF_PERMISSION_UDEV_RULES: Install udev rules on the host.
 *
 * Permissions of an application.
 */
typedef enum {
    MF_PERMISSION_UNKNOWN,
    MF_PERMISSION_HOST_COMMANDS,
    MF_PERMISSION_HOST_TMP,
    MF_PERMISSION_SYSTEM_SERVICES,
    MF_PERMISSION_UDEV_RULES,
    /*< private >*/
    MF_PERMISSION_LAST
} MfPermission;

const char                *mf_permission_to_string(MfPermission permission);
MfPermission               mf_permission_from_string(const char *permission_str);
gboolean                   mf_permission_is_implied(MfPermission permission);
gboolean                   mf_permission_is_privileged(MfPermission permission);

typedef struct _MfBaseInfo MfBaseInfo;

#define MF_TYPE_BASE_INFO (mf_base_info_get_type())
GType       mf_base_info_get_type(void);

MfBaseInfo *mf_base_info_copy(const MfBaseInfo *info);
void        mf_base_info_free(MfBaseInfo *info);
G_DEFINE_AUTOPTR_CLEANUP_FUNC(MfBaseInfo,
                              mf_base_info_free)

const char     *mf_base_info_get_id(const MfBaseInfo *info);
MfComponentKind mf_base_info_get_kind(const MfBaseInfo *info);
const char     *mf_base_info_get_version(const MfBaseInfo *info);
uint64_t        mf_base_info_get_revision(const MfBaseInfo *info);
const char     *mf_base_info_get_identity(const MfBaseInfo *info);
const char     *mf_base_info_get_content_hash(const MfBaseInfo *info);
gboolean        mf_base_info_is_exact(const MfBaseInfo *info);

#define MF_TYPE_MANIFEST (mf_manifest_get_type())
G_DECLARE_DERIVABLE_TYPE(MfManifest, mf_manifest, MF, MANIFEST, GObject)

struct _MfManifestClass {
    GObjectClass parent_class;
    /*< private >*/
    gpointer     padding[8];
};

MfManifest       *mf_manifest_new_from_data(const char *data,
                                            ssize_t     length,
                                            GError    **error);
MfManifest       *mf_manifest_new_from_bytes(GBytes  *bytes,
                                             GError **error);
MfManifest       *mf_manifest_new_from_file(const char *path,
                                            GError    **error);

GBytes           *mf_manifest_get_data(MfManifest *manifest);

const char       *mf_manifest_get_component_id(MfManifest *manifest);
MfComponentKind   mf_manifest_get_kind(MfManifest *manifest);
const char       *mf_manifest_get_version(MfManifest *manifest);
uint64_t          mf_manifest_get_revision(MfManifest *manifest);
const char       *mf_manifest_get_architecture(MfManifest *manifest);
gboolean          mf_manifest_is_sdk(MfManifest *manifest);
const char       *mf_manifest_get_identity(MfManifest *manifest);
const char       *mf_manifest_get_content_hash(MfManifest *manifest);

const MfBaseInfo *mf_manifest_get_base(MfManifest *manifest);
const MfBaseInfo *mf_manifest_get_base_sdk(MfManifest *manifest);

const char       *mf_manifest_get_image_file(MfManifest *manifest);
uint64_t          mf_manifest_get_image_size(MfManifest *manifest);
const char       *mf_manifest_get_image_checksum(MfManifest    *manifest,
                                                 MfChecksumKind kind);
const char       *mf_manifest_get_verity_hash(MfManifest *manifest);
uint64_t          mf_manifest_get_data_offset(MfManifest *manifest);
uint64_t          mf_manifest_get_data_size(MfManifest *manifest);
uint64_t          mf_manifest_get_hash_offset(MfManifest *manifest);
uint64_t          mf_manifest_get_hash_size(MfManifest *manifest);

const char       *mf_manifest_get_command(MfManifest *manifest);

MfIntegration    *mf_manifest_get_integration(MfManifest *manifest);
gboolean          mf_manifest_check_integration(MfManifest *manifest,
                                                GError    **error);

gboolean          mf_manifest_has_permission(MfManifest  *manifest,
                                             MfPermission permission);
gboolean          mf_manifest_check_permissions(MfManifest *manifest,
                                                GError    **error);
gboolean          mf_manifest_is_privileged(MfManifest *manifest);

G_END_DECLS
