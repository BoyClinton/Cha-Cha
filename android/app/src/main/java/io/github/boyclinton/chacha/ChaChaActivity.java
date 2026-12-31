package io.github.boyclinton.chacha;

import android.Manifest;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.net.Uri;
import android.os.Build;
import android.os.Environment;
import android.provider.DocumentsContract;
import android.provider.Settings;

import org.libsdl.app.SDLActivity;

import java.io.File;

// Cha-Cha's activity: SDL's, which loads libSDL3.so and libmain.so (the game) and calls its SDL_main.
//
// Choosing the game folder (runtime/boot/game_folder.cpp): the game reads its files by path, so a folder outside the
// app's own needs "All files access" (Android 11 and up; the storage permission on Android 10). It is asked for only when
// the player chooses to pick a folder; a game in the app's own folder needs none.
public class ChaChaActivity extends SDLActivity {
    private static final int REQUEST_ACCESS = 0x4343, REQUEST_FOLDER = 0x4344;
    private static final String NONE = "";

    private volatile String chosenFolder;  // null while the player chooses, NONE when nothing usable was chosen

    @Override
    protected String[] getLibraries() {
        return new String[] { "SDL3", "main" };
    }

    // Called from the game's thread: asks for the access if it is missing, then shows the system's folder picker.
    public void chooseGameFolder() {
        chosenFolder = null;
        runOnUiThread(() -> {
            if (hasAccess()) pickFolder();
            else askForAccess();
        });
    }

    // Called from the game's thread: the chosen folder's path, "" when there is none, null while it is being chosen.
    public String getChosenGameFolder() {
        return chosenFolder;
    }

    private boolean hasAccess() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) return Environment.isExternalStorageManager();
        return checkSelfPermission(Manifest.permission.READ_EXTERNAL_STORAGE) == PackageManager.PERMISSION_GRANTED;
    }

    private void askForAccess() {
        if (Build.VERSION.SDK_INT < Build.VERSION_CODES.R) {
            requestPermissions(new String[] { Manifest.permission.READ_EXTERNAL_STORAGE }, REQUEST_ACCESS);
            return;
        }
        try {
            startActivityForResult(new Intent(Settings.ACTION_MANAGE_APP_ALL_FILES_ACCESS_PERMISSION,
                                              Uri.parse("package:" + getPackageName())), REQUEST_ACCESS);
        } catch (Exception e) {  // devices without the per-app page: the list of all apps
            try {
                startActivityForResult(new Intent(Settings.ACTION_MANAGE_ALL_FILES_ACCESS_PERMISSION), REQUEST_ACCESS);
            } catch (Exception e2) {
                chosenFolder = NONE;
            }
        }
    }

    private void pickFolder() {
        try {
            startActivityForResult(new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE), REQUEST_FOLDER);
        } catch (Exception e) {  // no picker on this device
            chosenFolder = NONE;
        }
    }

    private void accessAnswered() {
        if (hasAccess()) pickFolder();
        else chosenFolder = NONE;
    }

    @Override
    public void onRequestPermissionsResult(int requestCode, String[] permissions, int[] grantResults) {
        if (requestCode == REQUEST_ACCESS) accessAnswered();
        else super.onRequestPermissionsResult(requestCode, permissions, grantResults);
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        if (requestCode == REQUEST_ACCESS) {
            accessAnswered();
        } else if (requestCode == REQUEST_FOLDER) {
            chosenFolder = resultCode == RESULT_OK && data != null && data.getData() != null ? pathOf(data.getData()) : NONE;
        } else {
            super.onActivityResult(requestCode, resultCode, data);
        }
    }

    // The path behind a picked folder: "primary:Games/MH3U" is in the shared storage, "1A2B-3C4D:MH3U" on an SD card or
    // USB drive. Folders of cloud apps have no path.
    private static String pathOf(Uri tree) {
        if (!"com.android.externalstorage.documents".equals(tree.getAuthority())) return NONE;
        final String id = DocumentsContract.getTreeDocumentId(tree);
        final int colon = id.indexOf(':');
        if (colon < 0) return NONE;
        final String volume = id.substring(0, colon), rest = id.substring(colon + 1);
        final File root;
        if ("primary".equals(volume)) root = Environment.getExternalStorageDirectory();
        else if ("home".equals(volume)) root = Environment.getExternalStoragePublicDirectory(Environment.DIRECTORY_DOCUMENTS);
        else root = new File("/storage", volume);
        final File folder = rest.isEmpty() ? root : new File(root, rest);
        return folder.isDirectory() ? folder.getAbsolutePath() : NONE;
    }
}
