#ifndef CYD_RECOVERABLE_FILE_H
#define CYD_RECOVERABLE_FILE_H
namespace RecoverableFile {
// Preserve the only surviving generation before reusing a temporary filename.
// Loaders still validate contents; this step never declares a file valid.
template<class Store> constexpr bool prepare(Store& store) {
  if (store.currentExists()) return true;
  if (store.backupExists()) return store.restoreBackup();
  return !store.temporaryExists() || store.recoverTemporary();
}
// Called only after the temporary file is closed and its full readback agrees.
// Keep the previous generation after success. A restart between renames leaves
// either current or backup readable. A verified temporary file is a last resort.
template<class Store> constexpr bool promote(Store& store) {
  const bool hadCurrent = store.currentExists();
  if (hadCurrent) {
    if (!store.removeBackup() || !store.archiveCurrent()) return false;
  }
  if (!store.promoteTemporary()) {
    if (hadCurrent) store.restoreBackup();
    return false;
  }
  return true;
}
}
#endif
