#ifndef ROO__LANG__IO__FS_H
#define ROO__LANG__IO__FS_H

#include <roo/exec.h>

namespace Roo
{
  /*!
   * @brief Return directory entries for a path, optionally filtered by options.
   *
   * Returns a vector of maps containing :name, :path, and :type.
   * Hidden dotfile entries are excluded by default.
   *
   * Usage:
   * @code
   * (roo.io/list-directory! "assets")
   * => [{:name "config.edn" :path "assets/config.edn" :type :file}]
   *
   * (roo.io/list-directory! "assets" {:directories? false :filter "*.edn"})
   * => [{:name "config.edn" :path "assets/config.edn" :type :file}]
   *
   * (roo.io/list-directory! "assets" {:hidden? true :filter ["*.edn" ".*"]})
   * @endcode
   *
   * | Arg     | Description                                                        |
   * | ------- | ------------------------------------------------------------------ |
   * | path    | The directory path to list.                                        |
   *
   * | Arg     | Description                                                        |
   * | ------- | ------------------------------------------------------------------ |
   * | path    | The directory path to list.                                        |
   * | options | Map with :files?, :directories?, :hidden?, :dotfiles?,             |
   * |         | and :filter options. :filter is a string or vector of strings.     |
   */
  FUNC(ListDirectoryBangFunction, list_directory, list_directory_with_options)

  /*!
   * @brief Walk a filesystem tree with userspace keep and descent criteria.
   *
   * Returns records containing :entry and :metadata maps in deterministic,
   * depth-first order. Criteria receive those two maps as arguments. Metadata
   * initially contains :root, :relative-path, :depth, :root?, and :symlink?.
   * The root is visited with relative path "." and depth 0.
   *
   * By default, regular files are kept, directories are descended, hidden
   * entries are excluded, and directory symlinks are not descended. Directory
   * children are listed only after :descend? accepts their parent, and each
   * listing is completed before traversal continues into a child.
   *
   * Usage:
   * @code
   * (roo.io/walk! "src")
   *
   * (roo.io/walk! "."
   *   {:descend? (fn [entry metadata]
   *                (not (= "build" (:relative-path metadata))))
   *    :keep? (fn [entry metadata]
   *             (= ".roo" (roo.io/extension (:path entry))))})
   * @endcode
   *
   * | Arg     | Description                                                        |
   * | ------- | ------------------------------------------------------------------ |
   * | root    | Existing file or directory at which traversal starts.              |
   *
   * | Arg     | Description                                                        |
   * | ------- | ------------------------------------------------------------------ |
   * | root    | Existing file or directory at which traversal starts.              |
   * | options | Map with optional :descend?, :keep?, and :hidden? values.          |
   */
  FUNC(WalkBangFunction, walk, walk_with_options)

  /*!
   * @brief Create one new directory and return its canonical absolute path.
   *
   * The parent must already exist. Any existing entry at the requested path,
   * including a directory or symlink, causes an error. Parent directories are
   * resolved before creation; no parent tree is created.
   *
   * @code
   * (roo.io/mkdir! "/tmp/new-example") => "/tmp/new-example"
   * @endcode
   *
   * @param path Path of the directory to create in the active filesystem.
   * @return The created directory's canonical absolute path string.
   */
  FUNC(MkDirBangFunction, create_directory)

  /*!
   * @brief Create a new directory and any missing parents.
   *
   * Any existing entry at the requested path, including a directory or symlink,
   * causes an error. Existing parent directories are reused.
   *
   * @code
   * (roo.io/mkdirs! "/tmp/new-example/nested") => "/tmp/new-example/nested"
   * @endcode
   *
   * @param path Path of the directory to create in the active filesystem.
   * @return The created directory's canonical absolute path string.
   */
  FUNC(MkDirsBangFunction, create_directory)

  /*!
   * @brief Query whether any filesystem entry exists at a path.
   *
   * Usage:
   * @code
   * (roo.io/exists? "assets/config.edn") => true
   * (roo.io/exists? "missing.edn") => false
   * @endcode
   *
   * | Arg   | Description                                                        |
   * | ----- | ------------------------------------------------------------------ |
   * | path  | The path to query.                                                 |
   */
  FUNC(ExistsPFunction, exists_p)

  /*!
   * @brief Query whether a path exists and is a regular file.
   *
   * Usage:
   * @code
   * (roo.io/file? "assets/config.edn") => true
   * (roo.io/file? "assets") => false
   * @endcode
   *
   * | Arg   | Description                                                        |
   * | ----- | ------------------------------------------------------------------ |
   * | path  | The path to query.                                                 |
   */
  FUNC(FilePFunction, file_p)

  /*!
   * @brief Query whether a path exists and is a directory.
   *
   * Usage:
   * @code
   * (roo.io/directory? "assets") => true
   * (roo.io/directory? "assets/config.edn") => false
   * @endcode
   *
   * | Arg   | Description                                                        |
   * | ----- | ------------------------------------------------------------------ |
   * | path  | The path to query.                                                 |
   */
  FUNC(DirectoryPFunction, directory_p)

  /*!
   * @brief Return metadata about a filesystem path.
   *
   * The returned map contains :exists?, :type, :size, and :modified-ms.
   * Missing paths return nil for fields that have no value.
   *
   * Usage:
   * @code
   * (roo.io/stat! "assets/config.edn")
   * => {:exists? true :type :file :size 123 :modified-ms 1780000000000}
   *
   * (roo.io/stat! "missing.edn")
   * => {:exists? false :type nil :size nil :modified-ms nil}
   * @endcode
   *
   * | Arg   | Description                                                        |
   * | ----- | ------------------------------------------------------------------ |
   * | path  | The path to inspect.                                               |
   */
  FUNC(StatBangFunction, stat)

  /*!
   * @brief Resolve a path to an absolute path using the active filesystem.
   *
   * Usage:
   * @code
   * (roo.io/absolute-path! "assets/config.edn")
   * => "/project/assets/config.edn"
   * @endcode
   *
   * | Arg   | Description                                                        |
   * | ----- | ------------------------------------------------------------------ |
   * | path  | The path to resolve.                                               |
   */
  FUNC(AbsolutePathBangFunction, absolute_path)

  /*!
   * @brief Return the process current directory according to the active filesystem.
   *
   * Usage:
   * @code
   * (roo.io/current-directory!) => "/project"
   * @endcode
   */
  FUNC(CurrentDirectoryBangFunction, current_directory)

  /*!
   * @brief Return the current user's home directory according to the active filesystem.
   *
   * Usage:
   * @code
   * (roo.io/home-directory!) => "/home/user"
   * @endcode
   */
  FUNC(HomeDirectoryBangFunction, home_directory)

  /*!
   * @brief Return the path to the system's temporary directory.
   * @since 0.1.0
   *
   * Returns the directory designated for temporary files by the active
   * filesystem. The returned directory is not created or modified.
   *
   * Usage:
   * @code
   * (roo.io/tmp-dir!) => "/tmp"
   * @endcode
   *
   * @return The path to the temporary directory.
   */
  FUNC(TmpDirBangFunction, tmp_dir)

} // namespace Roo

#endif
